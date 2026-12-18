"""BareOS host tooling: python -m tools [build|run|test|clean]"""
import sys

from . import build, qemu


def test():
    from tests import smoke
    try:
        smoke.main()
    except Exception as e:
        sys.exit(f"smoke test failed: {type(e).__name__}: {e}")


COMMANDS = {"build": build.build, "run": qemu.run_qemu, "test": test, "clean": build.clean}

cmd = sys.argv[1] if len(sys.argv) > 1 else "run"
if cmd not in COMMANDS:
    sys.exit(f"usage: python -m tools [{'|'.join(COMMANDS)}]")
COMMANDS[cmd]()
