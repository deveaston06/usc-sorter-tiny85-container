import os
import re
from SCons.Script import ARGUMENTS

Import("env")

UDID_OFFSET = 0  # Matches EEPROM_UDID_OFFSET = 0 (bytes 0..8)


def to_ihex(data: bytes, offset: int = 0) -> str:
    rec = bytes([len(data), (offset >> 8) & 0xFF, offset & 0xFF, 0x00]) + data
    checksum = (-sum(rec)) & 0xFF
    data_line = ":" + (rec + bytes([checksum])).hex().upper()
    return f"{data_line}\n:00000001FF\n"


def _parse_udid_to_eep(env) -> str:
    raw = os.environ.get("UDID", "").strip()
    if not raw:
        raise ValueError("Set UDID=0x<18 hex chars> to burn EEPROM.")

    hex_str = raw[2:] if raw.lower().startswith("0x") else raw
    if not re.fullmatch(r"[0-9a-fA-F]{18}", hex_str):
        raise ValueError(
            f"Invalid UDID='{raw}'. Expected 9 bytes (18 hex chars), e.g. 0x000100850000004201."
        )

    udid_bytes = bytes.fromhex(hex_str)
    build_dir = env.subst("$BUILD_DIR")
    os.makedirs(build_dir, exist_ok=True)
    eep_path = os.path.join(build_dir, f"udid_{hex_str.lower()}.eep")

    with open(eep_path, "w", encoding="ascii") as f:
        f.write(to_ihex(udid_bytes, UDID_OFFSET))

    if int(ARGUMENTS.get("PIOVERBOSE", 0)):
        print(f"[ARCBus] Prepared EEPROM UDID image: {eep_path}")
    return eep_path


def prepare_udid_upload(source, target, env):
    if not os.environ.get("UDID", "").strip():
        return

    eep_path = _parse_udid_to_eep(env)
    upload_cmd = env.get("UPLOADCMD", "")
    eeprom_arg = f' -U eeprom:w:"{eep_path}":i'
    if "-U eeprom:" not in upload_cmd:
        if "$SOURCE" in upload_cmd:
            env.Replace(UPLOADCMD=upload_cmd + eeprom_arg)
        else:
            env.Replace(
                UPLOADCMD=(
                    "$UPLOADER $UPLOADERFLAGS "
                    '-U flash:w:"$SOURCE":i' + eeprom_arg
                )
            )


def burn_eeprom_only(source, target, env):
    eep_path = _parse_udid_to_eep(env)
    cmd = f'$UPLOADER $UPLOADERFLAGS -U eeprom:w:"{eep_path}":i'
    return env.Execute(cmd)


env.AddPreAction("upload", prepare_udid_upload)
env.AddCustomTarget(
    name="burn_eeprom",
    dependencies=None,
    actions=[burn_eeprom_only],
    title="Burn UDID EEPROM Only",
    description="Write 9-byte UDID to ATtiny85 EEPROM without flashing firmware",
)