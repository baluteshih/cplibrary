# Documentation theme and local preview

The theme uses verification-helper metadata and overrides Jekyll layouts, includes, and assets through `static/`. It does not modify the library or test drivers. Library and Tests have separate index pages; source pages keep their `<source-path>.html` URLs. CI prepares documentation metadata before running verification-helper.

The homepage uses `.verify-helper/docs/index.md`. UI copy is English; Chinese aliases remain available in search. See [STYLE.md](STYLE.md) for copy rules and the reviewed third-party skills.

## Preview

Preview requires Python with online-judge-verify-helper, PyYAML and setuptools<81, plus Ruby with Jekyll 4, kramdown-parser-gfm and Rouge. The commands below assume a virtual environment at `/tmp/cplibrary-docs-venv`.

From the repository root:

```sh
# Rebuild styles/layouts with the existing generated metadata, then serve.
PATH="/tmp/cplibrary-docs-venv/bin:$PATH" python3 .verify-helper/preview_docs.py

# Refresh source/documentation metadata first. This does not run OJ tests.
PATH="/tmp/cplibrary-docs-venv/bin:$PATH" python3 .verify-helper/preview_docs.py --refresh --compiler /opt/homebrew/bin/g++-16
```

Open http://127.0.0.1:4173/cplibrary/ or http://127.0.0.1:4173/cplibrary/tests/ . Stop with Ctrl+C. If the port is occupied, stop the previous server or pass `--port 4174`. Use `--build-only` to generate HTML without starting a server.

Generated Markdown is in the already-ignored `.verify-helper/markdown/`; HTML defaults to `/tmp/cplibrary-docs-preview/cplibrary/`. The compiler option temporarily changes PATH for metadata collection, leaving `.verify-helper/config.toml` and CI unchanged. macOS system g++ may be Apple Clang and may not support the configured gnu++23 spelling.

The helper scans sources before applying documentation exclusions. Draft tmt packages under `docs/problems/` can produce missing-header diagnostics during this scan; they are excluded from the rendered site. A successful documentation build does not establish that all source code compiles.

## Behavior

- Categories filter the directory listing instead of scrolling. Library parent categories include their descendants, and All files clears the category selection. The selected category is stored in the URL, so reload and browser Back/Forward retain it. Test status and category filters are applied together.
- Test directories containing `.tmt` are grouped under their parent; other directory groups retain their full paths. Both preview and CI run `.verify-helper/prepare_docs.py` before documentation generation. The grouping and expanded alias JSON files under `static/_data/` are ignored build outputs; do not edit or commit them. New tmt packages are detected from the filesystem on the next CI run.
- Tests starts with All, Passed, Failed, and Pending counts plus a status bar. Counts use generated helper records and remain visible without JavaScript. Selecting a count filters the directory list and hides empty groups; All restores the full list.
- Cmd/Ctrl+K opens search. Arrow keys select results; Enter opens one; Esc closes search. Scope defaults to the current Library or Tests section.
- Fuse.js 7.1.0 is bundled with its license. Search uses names, paths, documented function signatures, summaries, and aliases. It does not parse every C++ API or send queries to a search service.
- Aliases are maintained in `aliases.yml`, without editing JavaScript. See the example below.
- Verification statuses come from the helper. Local and remote records may differ; preview does not rerun tests.
- Write inline TeX such as `$|x|$` directly in documentation, including table cells. Preview and publication both use `prepare_docs.py` to save the affected Markdown bodies in the generated `static/_data/math_markdown.json`. The document layout passes those bodies through `markdownify` with TeX pipes encoded as HTML entities. This keeps kramdown from splitting the math into columns while preserving the pipes for MathJax.
- MathJax retains the helper's CDN dependency. CSS, search, and fonts do not depend on a CDN.
- Every page credits [online-judge-tools/verification-helper](https://github.com/online-judge-tools/verification-helper).

## Files

- `_config.yml`: title, base URL, repository, source branch, exclusions.
- `static/_layouts/page.html`: shared navigation, search, sidebar, footer.
- `static/_layouts/toppage.html` and `static/tests.html`: directory pages.
- `static/_layouts/document.html`: source and test detail pages.
- `static/search-index.json`: generated search index, excluding full source code.
- `static/assets/css/library.css`: colors, code highlighting, responsive layout.
- `static/assets/js/library.js`: search and UI interactions.
- `aliases.yml`: editable file paths/glob patterns and their search keywords.
- `../prepare_docs.py`: shared metadata preparation for CI and preview.

## Adding search aliases

Edit `.verify-helper/docs/aliases.yml`:

```yaml
"Geometry/convex.hpp":
  - convex hull
  - 凸包

"DataStructure/*SegmentTree.hpp":
  - segment tree
  - 線段樹
```

Paths are relative to the repository root and case-sensitive. Use `*` within one directory component, or `**` for any number of directory levels. All matching rules contribute keywords, with duplicates removed. An empty list adds no keywords. Chinese keywords remain search-only.

Run preview to rebuild locally, or commit the YAML changes and let CI regenerate the index. To build with `oj-verify docs` directly, prepare metadata first:

```sh
python3 .verify-helper/prepare_docs.py
oj-verify docs
python3 .verify-helper/preview_docs.py --build-only
```

Preparation requires PyYAML, which is already installed by the workflow. Invalid alias configuration fails the metadata step before documentation generation.

The CI metadata step has been updated, but no remote workflow or deployment has been triggered from this task. DOM checks cover the interactive controls and local links; browser automation was unavailable for visual inspection.
