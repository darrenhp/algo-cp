import unittest

from compact import compact
from style import check_style


class StyleTest(unittest.TestCase):
    def test_reject_dense_branches(self):
        for code in [
            "for (auto x : a) for (int y = 0; y <= h; ++y) {",
            "if (bad) f[y] = 0; else if (y) f[y] += f[y-1];",
            "if (!seen[v]) seen[v] = true, q.push_back(v);",
            "if (!ok) return p = pp, true;",
            "for (auto [u, v] : e) if (u != v) add(u, v), add(v, u);",
        ]:
            with self.subTest(code=code), self.assertRaises(ValueError):
                check_style("sample", code)

    def test_simple_cases(self):
        for code in [
            "for (auto [u, v] : e) if (u != v) add(u, v);",
            "if (ok) return std::pair<int, std::vector<int>>{u, vs};",
            "if (match_l[i] >= 0) continue;",
            'if (x) emit("a,b; else"); // for (;;) while (true)',
            "std::vector<int> left(n, -1), right(m, -1);",
        ]:
            check_style("sample", code)

    def test_filter(self):
        loop = "for (int v : g[u])"
        body = "    if (ok(v)) {\n        seen[v] = true;\n        q.push(v);\n    }\n"
        expected = loop + " if (ok(v)) {\n    seen[v] = true;\n    q.push(v);\n}\n"
        self.assertEqual(compact(loop + "\n" + body), expected)
        self.assertEqual(compact(expected), expected)
        for tail in [
            "    if (x) f();\n    else g();\n",
            "    if (" + "x" * 90 + ") f();\n",
            "    for (auto x : a) f(x);\n",
        ]:
            code = loop + "\n" + tail
            self.assertEqual(compact(code), code)


class HeaderTest(unittest.TestCase):
    def test_guard_precedes_includes(self):
        from pathlib import Path
        from tempfile import TemporaryDirectory

        from shared import check_namespace

        with TemporaryDirectory() as tmp:
            p = Path(tmp) / "test.hpp"
            guard = "#ifndef CP_TEST\n#define CP_TEST\n"
            include = "#include <vector>\n"
            p.write_text("/* source */\n" + guard + include + "#endif\n")
            self.assertEqual(check_namespace(p), "CP_TEST")
            for text in [include + guard + "#endif\n", guard + "#endif\n" + include]:
                p.write_text(text)
                with self.assertRaises(ValueError):
                    check_namespace(p)


class ExampleTest(unittest.TestCase):
    def test_roundtrip(self):
        from example_text import decode_example, encode_example

        code = 'if (a || b) out << "\\n";\nassert((x | y) == z);\n'
        field = encode_example(code)
        self.assertNotIn("|", field)
        self.assertNotIn("\n", field)
        self.assertEqual(decode_example(field), code)
        self.assertEqual(decode_example(r"f();\ng();"), "f();\ng();")
