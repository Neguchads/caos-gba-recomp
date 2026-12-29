"""Create the local, input-only replay used to reach the first playable room."""
import argparse
from pathlib import Path


def events():
    buttons = (8, 1, 1, 128, 1, 16, 2, 1, 32, 1, 64, 2)
    for frame in range(0, 9000, 6):
        key = buttons[(frame // 12) % len(buttons)] if frame % 12 == 0 else 0
        yield frame, 1023 & ~key
    for frame in range(9000, 11000, 6):
        elapsed = frame - 9000
        key = 1 if elapsed % 60 == 0 else 8 if elapsed % 120 == 30 else 0
        yield frame, 1023 & ~key
    for frame in range(11000, 16501):
        elapsed = frame - 11000
        key = (16, 128, 32, 64)[(elapsed // 180) % 4]
        if elapsed % 60 < 2:
            key |= 1
        yield frame, 1023 & ~key


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path, help="New local replay file")
    args = parser.parse_args()
    with args.output.open("x", encoding="utf-8", newline="\n") as out:
        out.write("# gbarecomp-keyinput-v1\n")
        for frame, keys in events():
            out.write(f"{frame},0x{keys:03x}\n")


if __name__ == "__main__":
    main()
