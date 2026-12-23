"""Generate equivalent benchmark programs in the legacy and current formats."""

from pathlib import Path
import sys


def program(legacy: bool) -> str:
    code: list[tuple[str, tuple]] = []
    labels: dict[str, int] = {}

    def emit(op, *args):
        code.append((op, args))

    def label(name):
        labels[name] = len(code)

    def number(value):
        emit("CONST", *(("0", str(value)) if legacy else ("0x00", f"0x{value:08X}")))

    def none():
        emit("CONST", "3" if legacy else "0x04", "0")

    def string(id_):
        emit("CONST", "2" if legacy else "0x03", str(id_) if legacy else f"0x{id_:X}")

    def operation(id_):
        emit("MATH" if legacy else "OP", str(id_) if legacy else f"0x{id_:04X}")

    def call_and_discard(name):
        emit("CALL", name)
        emit("POP")

    def print_message(id_):
        string(id_)
        emit("HOST", "0" if legacy else "0x00")

    # Variables are the current integer, accumulated sum, and end of the range.
    number(1)
    emit("SET", 0)
    for batch in range(8):
        call_and_discard(f"batch-{batch}")
    emit("GET", 1)
    number(333833500)
    emit("EQ")
    emit("JMPF", "failure")
    none()
    emit("RET")

    label("loop")
    print_message(0)
    none()
    emit("RET")

    label("failure")
    print_message(1)
    none()
    emit("RET")

    for batch in range(8):
        label(f"batch-{batch}")
        number((batch + 1) * 125)
        emit("SET", 2)
        emit("CALL", "range")
        emit("RET")

    label("range")
    emit("GET", 0)
    emit("GET", 2)
    emit("GT")
    emit("JMPF", "range-body")
    none()
    emit("RET")

    label("range-body")
    call_and_discard("accumulate")
    call_and_discard("advance")
    emit("JMP", "range")

    label("accumulate")
    emit("GET", 1)
    emit("CALL", "square")
    operation(0)
    emit("SET", 1)
    none()
    emit("RET")

    label("square")
    emit("GET", 0)
    emit("DUP")
    operation(2)
    emit("RET")

    label("advance")
    emit("GET", 0)
    number(1)
    operation(0)
    emit("SET", 0)
    none()
    emit("RET")

    variable_type = "0" if legacy else "0x00"
    rows = ["*config", f"1:{labels['loop']}"]
    if not legacy:
        rows.append("*types")
    rows.append("*variables")
    rows.extend(f"{i}:{variable_type}" for i in range(3))
    rows.extend([
        "*strings",
        '0:"ok"' if legacy else '0x0:"ok"',
        '1:"unexpected sum"' if legacy else '0x1:"unexpected sum"',
        "*text",
    ])
    for index, (op, args) in enumerate(code):
        if op in {"CALL", "JMP", "JMPF"}:
            args = (labels[args[0]],)
        rows.append(f"{index}:{' '.join([op, *map(str, args)])}")
    return "\n".join(rows) + "\n"


if __name__ == "__main__":
    destination = Path(sys.argv[1])
    for version in ("legacy", "new"):
        (destination / f"sum-squares-{version}.txt").write_text(program(version == "legacy"))
