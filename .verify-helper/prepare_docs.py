#!/usr/bin/env python3
"""Prepare documentation metadata for local preview and CI. Does not run tests."""
import json
from pathlib import Path

import yaml

from math_pipes import front_matter, protect_math_pipes


def test_groups(root):
    test_root = root / 'test'
    groups = {}
    directories = {p.parent for p in test_root.rglob('*.test.cpp') if '.tmt' not in p.relative_to(test_root).parts}
    for directory in sorted(directories):
        owner = directory
        while owner != test_root:
            if (owner / '.tmt').is_dir():
                groups[directory.relative_to(root).as_posix()] = owner.parent.relative_to(root).as_posix()
                break
            owner = owner.parent
    return groups


def search_aliases(root):
    config = root / '.verify-helper/docs/aliases.yml'
    rules = yaml.safe_load(config.read_text(encoding='utf-8'))
    if rules is None:
        return {}
    if not isinstance(rules, dict):
        raise ValueError(f'{config}: expected a mapping of file patterns to keyword lists')
    aliases = {}
    for pattern, keywords in rules.items():
        if not isinstance(pattern, str) or not pattern or Path(pattern).is_absolute() or '..' in Path(pattern).parts:
            raise ValueError(f'{config}: expected a repository-relative file pattern, got {pattern!r}')
        if not isinstance(keywords, list) or any(not isinstance(word, str) or not word.strip() for word in keywords):
            raise ValueError(f'{config}: {pattern!r} must contain a list of nonempty strings')
        for path in sorted(root.glob(pattern)):
            if path.is_file():
                key = path.relative_to(root).as_posix()
                aliases[key] = list(dict.fromkeys(aliases.get(key, []) + keywords))
    return aliases


def math_markdown(root):
    # oj-verify all publishes immediately after generating the pages. Pass only
    # the affected Markdown bodies to Jekyll alongside the other site data.
    root = root.resolve()
    result = {}
    for path in (root / 'docs').rglob('*.md'):
        if path.is_relative_to(root / 'docs/problems'):
            continue
        source = path.read_text(encoding='utf-8')
        header = front_matter.match(source)
        if not header:
            continue
        protected = protect_math_pipes(source)
        if protected == source:
            continue
        target = (yaml.safe_load(header[1]) or {}).get('documentation_of')
        if not target:
            continue
        target_path = root / target[2:] if target.startswith('//') else path.parent / target
        key = target_path.resolve().relative_to(root).as_posix()
        result[key] = protected[header.end():]
    return result


def prepare_docs(root):
    # Read and validate user configuration before writing generated data.
    data = {'test_groups': test_groups(root), 'search_aliases': search_aliases(root),
            'math_markdown': math_markdown(root)}
    directory = root / '.verify-helper/docs/static/_data'
    directory.mkdir(parents=True, exist_ok=True)
    for name, values in data.items():
        destination = directory / f'{name}.json'
        content = json.dumps(values, indent=2, sort_keys=True, ensure_ascii=False) + '\n'
        if not destination.exists() or destination.read_text(encoding='utf-8') != content:
            destination.write_text(content, encoding='utf-8')
    print(f'Documentation metadata: {len(data["test_groups"])} grouped test directories, '
          f'{len(data["search_aliases"])} files with search aliases, '
          f'{len(data["math_markdown"])} pages with inline math pipes.')


if __name__ == '__main__':
    prepare_docs(Path(__file__).resolve().parent.parent)
