import socket
import subprocess
import sys
import time
from pathlib import Path

QEMU, BOOT_IMAGE, OUT = sys.argv[1], Path(sys.argv[2]), Path(sys.argv[3])
DATA_SIZE = 1024 * 1024
DUMP = OUT / "vga.bin"
KEYS = {" ": "spc", '"': "shift-apostrophe", "+": "shift-equal", "*": "shift-8", "-": "minus", "/": "slash", ".": "dot", ">": "shift-dot", "\n": "ret"}


def key(ch):
    if ch in KEYS:
        return KEYS[ch]
    return "shift-" + ch.lower() if ch.isupper() else ch


class Monitor:
    def __init__(self, port):
        deadline = time.time() + 10
        while True:
            try:
                self.sock = socket.create_connection(("127.0.0.1", port), timeout=5)
                break
            except OSError:
                if time.time() > deadline:
                    raise
                time.sleep(0.1)
        self.read_until()

    def read_until(self):
        data = b""
        while not data.endswith(b"(qemu) "):
            chunk = self.sock.recv(4096)
            if not chunk:
                break
            data += chunk

    def command(self, text):
        self.sock.sendall(text.encode() + b"\n")
        self.read_until()

    def screen(self):
        DUMP.unlink(missing_ok=True)
        self.command(f"pmemsave 0xb8000 4000 {DUMP.as_posix()}")
        raw = DUMP.read_bytes()[::2]
        return [raw[i:i + 80].decode("latin-1").rstrip() for i in range(0, 2000, 80)]

    def type(self, text):
        for ch in text:
            self.command(f"sendkey {key(ch)}")
            time.sleep(0.03)

    def press(self, name, times=1):
        for _ in range(times):
            self.command(f"sendkey {name}")
            time.sleep(0.03)

    def wait_for_input(self, text, timeout=15):
        deadline = time.time() + timeout
        while time.time() < deadline:
            lines = [l.strip() for l in self.screen() if l.strip()]
            if lines and lines[-1] == text:
                return
            time.sleep(0.2)
        raise AssertionError(f"timeout waiting for input line {text!r}; last line: {lines[-1] if lines else None!r}")

    def wait_for(self, text, timeout=15, exact=False):
        deadline = time.time() + timeout
        while time.time() < deadline:
            lines = self.screen()
            if any(text == l.strip() if exact else text in l for l in lines):
                return lines
            time.sleep(0.2)
        raise AssertionError(f"timeout waiting for {text!r}; screen:\n" + "\n".join(lines))


def run_command(mon, text, expect):
    mon.type(text + "\n")
    return mon.wait_for(expect, exact=True)


def boot(data):
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        port = s.getsockname()[1]
    cmd = [QEMU, "-drive", f"file={BOOT_IMAGE},format=raw,if=ide,index=0", "-display", "none", "-no-reboot",
           "-monitor", f"tcp:127.0.0.1:{port},server,nowait"]
    if data is not False:
        cmd += ["-drive", f"file={data},format=raw,if=ide,index=1"]
    proc = subprocess.Popen(cmd)
    return proc, Monitor(port)


def check_disk():
    image = OUT / "test-data.img"
    image.write_bytes(bytes(DATA_SIZE))
    for data, expect in ((image, "disk: 2048 sectors"), (False, "disk: not found")):
        proc, mon = boot(data)
        try:
            mon.wait_for(expect)
            mon.wait_for("$>")
        finally:
            proc.kill()
            proc.wait()
    image.unlink()


def check_persistence():
    image = OUT / "test-data.img"
    image.write_bytes(bytes(DATA_SIZE))
    proc, mon = boot(image)
    try:
        mon.wait_for("disk: no valid snapshot")
        mon.wait_for("$>")
        run_command(mon, "mkdir keep", "/ $>")
        run_command(mon, "echo saved > keep/f", "/ $>")
        run_command(mon, "rm /home/hell.txt", "/ $>")
    finally:
        proc.kill()
        proc.wait()

    proc, mon = boot(image)
    try:
        mon.wait_for("disk: snapshot loaded")
        mon.wait_for("$>")
        run_command(mon, "cat keep/f", "saved")
        lines = run_command(mon, "ls /home", "/ $>")
        assert not any(l.strip() == "hell.txt" for l in lines), "rm was not persisted"
    finally:
        proc.kill()
        proc.wait()

    data = bytearray(image.read_bytes())
    data[600] ^= 0xFF
    image.write_bytes(data)
    proc, mon = boot(image)
    try:
        mon.wait_for("disk: no valid snapshot")
        mon.wait_for("$>")
        lines = run_command(mon, "ls /", "home/")
        assert not any(l.strip() == "keep/" for l in lines), "corrupt image kept old tree"
        run_command(mon, "cat /home/hell.txt", "From Nikita Berezhnyj :)")
    finally:
        proc.kill()
        proc.wait()
    image.unlink()


def main():
    check_disk()
    check_persistence()
    image = OUT / "test-data.img"
    image.write_bytes(bytes(DATA_SIZE))
    proc, mon = boot(image)
    try:
        lines = mon.wait_for("$>")
        assert any("Welcome to BareOS" in l for l in lines), "banner missing"

        run_command(mon, 'echo "hi"', "hi")

        run_command(mon, "echo hello world", "hello world")
        run_command(mon, 'echo "a   b"', "a   b")
        run_command(mon, 'echo "x y" z', "x y z")
        run_command(mon, "calc 2 + 3", "5")
        run_command(mon, "calc 2+3", "5")
        run_command(mon, "calc 2+3*4", "14")
        run_command(mon, "calc 8/2*3-1", "11")
        run_command(mon, "calc -5+2", "-3")
        run_command(mon, "calc -2147483647-1", "-2147483648")
        run_command(mon, "calc 7/0", "Error: invalid expression or division by zero")

        run_command(mon, "mkdir work", "/ $>")
        run_command(mon, "mkdir work", "mkdir: cannot create directory 'work': File exists")
        run_command(mon, "cd work", "/work $>")
        run_command(mon, "pwd", "/work")
        run_command(mon, "touch a.txt", "/work $>")
        run_command(mon, "ls", "a.txt")
        run_command(mon, "ls /home", "hell.txt")
        run_command(mon, "tree /", "work/")
        run_command(mon, "cat nope", "cat: 'nope': No such file or directory")
        run_command(mon, "cd a.txt", "cd: 'a.txt': Not a directory")
        run_command(mon, "rmdir /work", "rmdir: failed to remove '/work': Directory not empty")
        run_command(mon, "rm a.txt", "/work $>")
        run_command(mon, "rm a.txt", "rm: cannot remove 'a.txt': No such file or directory")
        run_command(mon, "cd ..", "/ $>")
        run_command(mon, "rmdir work", "/ $>")
        run_command(mon, "ls work", "ls: cannot access 'work': No such file or directory")

        run_command(mon, "echo hi > f", "/ $>")
        run_command(mon, "cat f", "hi")
        run_command(mon, "echo yo >> f", "/ $>")
        run_command(mon, "cat f", "yo")
        run_command(mon, "echo new > f", "/ $>")
        run_command(mon, "cat f", "new")
        run_command(mon, "echo x > /nodir/f", "echo: '/nodir/f': No such file or directory")
        run_command(mon, "rm f", "/ $>")
        mon.type("help\n")
        lines = mon.wait_for("poweroff :  Power off the system")
        for name in ("help", "clear", "tree", "ls", "cd", "pwd", "mkdir", "rmdir", "touch", "rm", "cat", "echo", "calc", "color", "reboot", "poweroff"):
            assert any(l.startswith(name + " ") and " :  " in l for l in lines), f"help misses {name}"
        assert not any(w in l for l in lines for w in ("matrix", "wrtxt", "rmfile", "shutdown")), "help lists a removed command"

        mon.type('echo "hell"')
        mon.press("left")
        mon.type("o")
        mon.wait_for_input('/ $> echo "hello"')
        mon.press("ret")
        mon.wait_for("hello", exact=True)
        mon.type("echo abcd")
        mon.press("left", 2)
        mon.press("backspace")
        mon.wait_for_input("/ $> echo acd")
        mon.press("delete")
        mon.wait_for_input("/ $> echo ad")
        mon.press("right")
        mon.type("e")
        mon.wait_for_input("/ $> echo ade")
        mon.press("ret")
        mon.wait_for("ade", exact=True)

        run_command(mon, "echo aa1", "aa1")
        run_command(mon, "pwd", "/")
        run_command(mon, "echo bb2", "bb2")
        mon.press("up")
        mon.wait_for_input("/ $> echo bb2")
        mon.press("up")
        mon.wait_for_input("/ $> pwd")
        mon.press("up")
        mon.wait_for_input("/ $> echo aa1")
        mon.press("down")
        mon.wait_for_input("/ $> pwd")
        mon.press("down", 2)
        mon.wait_for_input("/ $>")
        mon.type("ec")
        mon.press("up")
        mon.wait_for_input("/ $> echo bb2")
        mon.press("up")
        mon.wait_for_input("/ $> echo aa1")
        mon.press("down")
        mon.wait_for_input("/ $> echo bb2")
        mon.press("down")
        mon.wait_for_input("/ $> ec")
        mon.press("backspace", 2)
        mon.type("zz")
        mon.press("up")
        mon.wait_for_input("/ $> zz")
        mon.press("backspace", 2)
        mon.press("up")
        mon.wait_for_input("/ $> echo bb2")
        mon.press("ret")

        run_command(mon, "color", "Usage: color <color_code>")
        run_command(mon, "color 2", "Text color changed")

        mon.type("clear\n")
        deadline = time.time() + 15
        while time.time() < deadline:
            lines = mon.screen()
            if not any("Welcome" in l or "calc" in l for l in lines):
                break
            time.sleep(0.2)
        text = [l for l in lines if l.strip()]
        assert not any("Welcome" in l or "calc" in l or "echo" in l for l in text), "screen not cleared:\n" + "\n".join(lines)
        assert len(text) <= 1, "screen not cleared:\n" + "\n".join(lines)

        mon.type("poweroff\n")
        try:
            proc.wait(timeout=15)
        except subprocess.TimeoutExpired:
            raise AssertionError("QEMU did not exit after poweroff")
    finally:
        proc.kill()
        proc.wait()
    print("smoke test passed")


if __name__ == "__main__":
    try:
        main()
    except Exception as e:
        sys.exit(f"smoke test failed: {e!r}")
