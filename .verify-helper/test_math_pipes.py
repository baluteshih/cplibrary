import html
import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from math_pipes import protect_math_pipes
from prepare_docs import prepare_docs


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

<div>$|raw|$</div>

~~~text
$|fenced|$
~~~

$$x | y$$
"""
        self.assertEqual(protect_math_pipes(source), source)

    def test_multiline(self):
        self.assertEqual(protect_math_pipes("$ |x| $"), "$ &#124;x&#124; $")
        self.assertEqual(protect_math_pipes("Value $a +\n|b|$.\n"), "Value $a +\n&#124;b&#124;$.\n")
        self.assertEqual(protect_math_pipes("One $\n\n| a | b |\n\n$"), "One $\n\n| a | b |\n\n$")

    @unittest.skipUnless(shutil.which('jekyll'), 'Jekyll is required for the publication test')
    def test_published_document(self):
        # Emulate oj-verify passing the original body to Jekyll without running preview_docs.py.
        theme = Path(__file__).resolve().parent / 'docs'
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            config = root / '.verify-helper/docs'
            site = config / 'static'
            shutil.copytree(theme / 'static/_layouts', site / '_layouts')
            shutil.copytree(theme / 'static/_includes', site / '_includes')
            (site / '_includes/highlight.html').touch()
            shutil.copy(theme / '_config.yml', site)
            (config / 'aliases.yml').write_text('{}')

            formula = '$[s-|L|,s+|R|]$'
            body = (f'The internal `SlopeTrick` represents $h=f^*$. The domain is {formula} of $f$.\n\n'
                    '| Formula | Code |\n|---|---|\n| $|x|$ | `a | b` |\n')
            doc = root / 'docs/Convex.md'
            doc.parent.mkdir()
            source = '---\ndocumentation_of: ../Convex.hpp\n---\n' + body
            doc.write_text(source)
            prepare_docs(root)
            self.assertEqual(doc.read_text(), source)
            page = '---\nlayout: document\ndata:\n  path: Convex.hpp\n---\n' + body
            (site / 'Convex.hpp.md').write_text(page)

            out = root / 'output'
            subprocess.run(['jekyll', 'build', '--safe', '--source', site, '--destination', out],
                           cwd=root, env=dict(os.environ, JEKYLL_NO_BUNDLER_REQUIRE='true'), check=True)
            result = html.unescape((out / 'Convex.hpp.html').read_text())
            self.assertIn(formula, result)
            self.assertIn('<td>$|x|$</td>', result)
            self.assertIn('a | b', result)
            self.assertEqual(result.count('<table>'), 1)
            self.assertEqual(result.count('<td>'), 2)


if __name__ == '__main__':
    unittest.main()
