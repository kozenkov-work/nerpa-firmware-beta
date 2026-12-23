#include "hosts/desktop/desktop_host.h"
#include "hosts/shared/memory_byte_source.hpp"
#include "vm/vm.h"

#include <stdexcept>
#include <string>

namespace {
class TestHost : public DesktopHost {
public:
    void debugPrint(const std::string& value) override { output += value + " "; }
    std::string output;
};

std::string run(const std::string& program, int steps) {
    decoder::MemoryByteSource source(program);
    nerpa::VM vm;
    TestHost host;
    vm.prepare(source);
    while (steps-- > 0) vm.step(host);
    return host.output;
}

void rejects(const std::string& types, const std::string& text, int steps) {
    try {
        run("*config\n1:0\n*types\n" + types + "\n*variables\n0:0x1000\n*strings\n*text\n" + text, steps);
    } catch (const std::runtime_error&) {
        return;
    }
    throw std::logic_error("Accepted invalid array program: " + types + "\n" + text);
}
} // namespace

int main() {
    const auto output = run(R"(*config
1:20
*types
0xffff:0x0005 0x1000
0x1000:0x0005 0x0003
*variables
0:0x1000
1:0xffff
*strings
0x00:"a"
0x01:"b"
*text
0:CONST 0x0005 0x1000
1:SET 0
2:GET 1
3:GET 0
4:CONST 0x00 0x00000001
5:MATH 0x0510
6:GET 0
7:CONST 0x03 0x00
8:CONST 0x03 0x01
9:CONST 0x00 0x00000002
10:MATH 0x0510
11:CONST 0x04 0
12:RET
20:GET 1
21:CONST 0x00 0x00000000
22:MATH 0x050E
23:CONST 0x00 0x00000000
24:MATH 0x050E
25:HOST 0x0000
26:GET 0
27:CONST 0x00 0x00000000
28:GET 0
29:CONST 0x00 0x00000001
30:MATH 0x050E
31:MATH 0x050F
32:GET 0
33:MATH 0x0511
34:MATH 0x000C
35:HOST 0x00
36:CONST 0x04 0
37:RET
)", 13 + 2 * 18);
    if (output != "a 2 b 2 ") throw std::logic_error("Unexpected array output: " + output);

    const auto equality = run(R"(*config
1:0
*types
0x1000:0x05 0x00
0x1001:0x05 0x00
*variables
0:0x1000
1:0x1000
*strings
*text
0:GET 0
1:DUP
2:EQ
3:MATH 0x020C
4:HOST 0x00
5:GET 0
6:GET 1
7:EQ
8:MATH 0x020C
9:HOST 0x00
10:GET 0
11:CONST 0x05 0x1001
12:EQ
13:MATH 0x020C
14:HOST 0x00
15:GET 0
16:CONST 0x00 0x00000007
17:CONST 0x00 0x00000001
18:MATH 0x0510
19:GET 1
20:CONST 0x00 0x00000007
21:CONST 0x00 0x00000001
22:MATH 0x0510
23:GET 0
24:GET 1
25:EQ
26:MATH 0x020C
27:HOST 0x00
28:GET 0
29:SET 1
30:GET 0
31:GET 1
32:EQ
33:MATH 0x020C
34:HOST 0x00
35:GET 1
36:CONST 0x00 0x00000008
37:CONST 0x00 0x00000001
38:MATH 0x0510
39:GET 0
40:GET 1
41:EQ
42:MATH 0x020C
43:HOST 0x00
44:CONST 0x04 0
45:RET
)", 46);
    if (equality != "true false false false true true ") {
        throw std::logic_error("Unexpected array equality: " + equality);
    }

    const std::string ints = "0x1000:0x0005 0x0000";
    rejects("", "0:RET", 0);
    rejects(ints + "\n" + ints, "0:RET", 0);
    rejects("0x1000:0x0005 0x1001", "0:RET", 0);
    rejects("0x1000:0x0005 0x1000", "0:RET", 0);
    rejects(ints, "0:CONST 0x05 0x1001", 1);
    rejects(ints, "0:GET 0\n1:CONST 0x00 0x00000000\n2:MATH 0x050E", 3);
    rejects(ints, "0:GET 0\n1:CONST 0x00 0xFFFFFFFF\n2:MATH 0x0510", 3);
    rejects(ints, "0:GET 0\n1:CONST 0x00 0x00000001\n2:MATH 0x0510", 3);
    rejects(ints, "0:GET 0\n1:CONST 0x02 1\n2:CONST 0x00 0x00000001\n3:MATH 0x0510", 4);
    rejects(ints + "\n0x1001:0x05 0x02", "0:CONST 0x05 0x1001\n1:SET 0", 2);
}
