# tree-sitter-move

[![CI](https://github.com/grammar-grove/tree-sitter-move/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-move/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for the Sui dialect of
[Move](https://docs.sui.io/concepts/sui-move-concepts), maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Extracted, with its history, from `external-crates/move/tooling/tree-sitter` in
[MystenLabs/sui](https://github.com/MystenLabs/sui). Upstream changes are merged in by hand; the
[polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit. The Aptos dialect of Move is a
separate grammar.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Known limitations

- `address a { module m {} }` blocks, which only the legacy edition has, leave `ERROR` nodes.
- `public const` and `public(package) const`, still an alpha feature of the compiler, do not parse.
- Attributes with empty parentheses or brackets, such as `#[mode()]` and `#[]`, do not parse.
- `spec` blocks are not part of the grammar.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## License

The grammar from MystenLabs/sui is under [Apache-2.0](LICENSE-Apache-2.0). The MIT notices of the grammars it started
from, by Tim Zakian and nonsense0202, are in [NOTICE](NOTICE). Our changes are [MIT](LICENSE).
