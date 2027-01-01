import unittest

from math_pipes import protect_math_pipes


class MathPipesTest(unittest.TestCase):
    def test_prose_and_table(self):
        source = "Slopes $s-|L|$ and $s+|R|$.\n\n| Formula | Code |\n|---|---|\n| $|x|$ | `a | b` |\n"
        expected = source.replace('|L|', '&#124;L&#124;').replace('|R|', '&#124;R&#124;').replace('|x|', '&#124;x&#124;')
        self.assertEqual(protect_math_pipes(source), expected)
        self.assertEqual(protect_math_pipes(expected), expected)

    def test_literal_contexts(self):
        source = """---
title: $|meta|$
---
``example `$|code|$`` and \\$literal. Inline <code>$|html|$</code>.

    $|indented|$

> ```cpp
> "$|fenced|$"
> ```

<pre>$|html|$</pre>

$$x | y$$
"""
        self.assertEqual(protect_math_pipes(source), source)

    def test_multiline(self):
        self.assertEqual(protect_math_pipes("$ |x| $"), "$ &#124;x&#124; $")
        self.assertEqual(protect_math_pipes("Value $a +\n|b|$.\n"), "Value $a +\n&#124;b&#124;$.\n")


if __name__ == '__main__':
    unittest.main()
