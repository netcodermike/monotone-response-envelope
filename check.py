from pathlib import Path
import json
import subprocess

ROOT = Path(__file__).resolve().parent
SPEC = json.loads((ROOT / "check.json").read_text(encoding="utf-8"))

import os


def prepare():
    (ROOT / "bin").mkdir(exist_ok=True)
    if os.name == "nt":
        command_line = ["cl", "/nologo", "/std:c++20", "/EHsc", "/W4", "/WX",
                        r"/Fe:bin\monotone-response.exe", r"/Fo:bin\main.obj", "main.cpp"]
        environment = os.environ.get("SURFINGCODER_VCVARS64")
        if environment:
            if not Path(environment).is_file() or any(char in environment for char in '"%!\r\n'):
                raise RuntimeError("Set SURFINGCODER_VCVARS64 to a valid Visual Studio environment script.")
            shell = os.environ.get("ComSpec", "cmd.exe")
            command_line = f'"{shell}" /d /c call "{environment}" >nul && ' + subprocess.list2cmdline(command_line)
    else:
        command_line = [os.environ.get("CXX", "c++"), "-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror",
                        "-pedantic", "-o", "bin/monotone-response", "main.cpp"]
    subprocess.run(command_line, cwd=ROOT, check=True, timeout=60)


def command():
    name = "monotone-response.exe" if os.name == "nt" else "monotone-response"
    return [str(ROOT / "bin" / name)]


def run(fixture):
    return subprocess.run([*command(), fixture], cwd=ROOT, capture_output=True,
                          text=True, encoding="utf-8", timeout=45)


if __name__ == "__main__":
    prepare()
    sample = run(SPEC["sample"])
    assert sample.returncode == 0, sample.stderr
    assert sample.stdout == SPEC['expected'], sample.stdout
    invalid = run(SPEC["invalid"])
    assert invalid.returncode == 2 and invalid.stderr, (invalid.stdout, invalid.stderr)
    print("Sample and invalid-input checks passed.")

if __name__ == "__main__":
    import tempfile
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / "descending.tsv"
        path.write_text("reading\tweight\n4\t1\n1\t1\n3\t3\n")
        output = subprocess.check_output([*command(), "--decreasing", path], text=True)
        assert "2\t3\t4\t2.5" in output and "error: 3" in output
        path.write_text("reading\tweight\n1+2\n")
        assert run(path).returncode == 2
