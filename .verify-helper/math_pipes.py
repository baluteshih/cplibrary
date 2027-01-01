"""Protect inline TeX pipes before kramdown's GFM table parser runs."""
import re
import sys
from pathlib import Path

from markdown_it import MarkdownIt


# Use block source ranges so fenced/indented code and raw HTML blocks remain
# byte-for-byte intact. CommonMark (without the table extension) sees whole rows.
blocks = MarkdownIt("commonmark")
front_matter = re.compile(r"\A---\r?\n.*?^---[ \t]*\r?\n", re.M | re.S)
inline = re.compile(
    r"\\[^\n]|"                                  # escaped Markdown character
    r"(?<!`)(?P<ticks>`+)(?!`).*?(?<!`)(?P=ticks)(?!`)|"
    r"<code\b[^>]*>.*?</code\s*>|\$\$.*?\$\$|"                              # native kramdown display math
    r"(?P<math>\$(?!\$)(?:\\.|[^$\\])*?\$(?!\$))",
    re.S,
)


def protect_math_pipes(source):
    header = front_matter.match(source)
    start = header.end() if header else 0
    body = source[start:]
    if '|' not in body or '$' not in body:
        return source
    lines = body.splitlines(keepends=True)

    def protect(match):
        text = match.group()
        # The browser decodes the entity to the original TeX before MathJax.
        return text.replace('|', '&#124;') if match['math'] else text

    for token in reversed(blocks.parse(body)):
        if token.type == 'inline' and token.map:
            first, last = token.map
            text = ''.join(lines[first:last])
            if '|' in text and '$' in text:
                lines[first:last] = [inline.sub(protect, text)]
    return source[:start] + ''.join(lines)


def prepare_math(paths):
    for path in paths:
        source = path.read_bytes()
        if b'$' in source and b'|' in source:
            result = protect_math_pipes(source.decode()).encode()
            if result != source:
                path.write_bytes(result)


if __name__ == '__main__':
    prepare_math(map(Path, sys.argv[1:]))
