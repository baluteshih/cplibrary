"""Protect inline TeX pipes before kramdown's GFM table parser runs."""
import re
import sys
from pathlib import Path

front_matter = re.compile(r"\A---\r?\n(.*?)^---[ \t]*\r?\n", re.M | re.S)
# Keep this step usable by the existing publisher without extra packages.
# Skip code and raw HTML, and never pair dollars across paragraphs.
literal = re.compile(
    r"^(?:[ \t]*>)*[ \t]*(?P<fence>`{3,}|~{3,})[^\n]*\n"
    r".*?(?:^(?:[ \t]*>)*[ \t]*(?P=fence)[`~]*[ \t]*\r?$|\Z)|"
    r"^(?:[ \t]*> ?)*(?: {4}|\t)[^\n]*|"
    r"<!--.*?-->|<(?P<tag>pre|script|style|textarea|code)\b[^>]*>.*?</(?P=tag)\s*>|"
    r"^ {0,3}<(?P<block>[a-z][\w-]*)\b[^>]*>.*?</(?P=block)\s*>[ \t]*\r?$|"
    r"\n[ \t]*\r?\n",
    re.M | re.S | re.I,
)
inline = re.compile(
    r"\\[^\n]|"                                  # escaped Markdown character
    r"(?<!`)(?P<ticks>`+)(?!`).*?(?<!`)(?P=ticks)(?!`)|"
    r"\$\$.*?\$\$|"                              # native kramdown display math
    r"(?P<math>\$(?!\$)(?:\\.|[^$\\])*?\$(?!\$))",
    re.S,
)


def protect_math_pipes(source):
    header = front_matter.match(source)
    start = header.end() if header else 0
    body = source[start:]
    if '|' not in body or '$' not in body:
        return source

    def protect(match):
        text = match.group()
        # The browser decodes the entity to the original TeX before MathJax.
        return text.replace('|', '&#124;') if match['math'] else text

    pieces = [source[:start]]
    pos = 0
    for block in literal.finditer(body):
        pieces.append(inline.sub(protect, body[pos:block.start()]))
        pieces.append(block.group())
        pos = block.end()
    pieces.append(inline.sub(protect, body[pos:]))
    return ''.join(pieces)


def prepare_math(paths):
    for path in paths:
        source = path.read_bytes()
        if b'$' in source and b'|' in source:
            result = protect_math_pipes(source.decode()).encode()
            if result != source:
                path.write_bytes(result)


if __name__ == '__main__':
    prepare_math(map(Path, sys.argv[1:]))
