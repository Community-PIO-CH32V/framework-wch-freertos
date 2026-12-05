# Maintaining framework-wch-freertos

Every chip series in `FreeRTOS_<series>/` is **WCH's FreeRTOS port from the
series' EVT package plus our patches**, and the branch holds the result with
the patches applied. PlatformIO uses this repository as it is; nothing has to
run before a build.

| What | Where |
|---|---|
| WCH's files, untouched apart from UTF-8 and LF | tag `wch/<series>/<version>` (one orphan commit per release, not on any branch) |
| Our changes, one concern each, with the reason | `patches/<series>/NNNN-*.patch` (`git format-patch` format) |
| Which WCH release each series is, which upstream folders it mirrors, and which WCH file each of ours is | `vendor/manifest.json` |
| The tool (shared with framework-wch-noneos-sdk) | `tools/wch_vendor.py` |
| What each series is and what each patch is for | `docs/INVENTORY.md` |

Fetch the baseline tags once: `git fetch origin 'refs/tags/wch/*:refs/tags/wch/*'`.

WCH publishes each EVT package on GitHub as `github.com/openwch/<chip>`; the
FreeRTOS port is an example in it (`EVT/EXAM/...`). The version is the EVT
release, read from the chip header's `__..._STDPERIPH_VERSION_MAIN/SUB` (CH32)
or the commit message (CH5xx). Two early CH32 releases without those macros
are named by date.

## Mirror rules

Each series has `mirror` rules in the manifest: an upstream folder (or file)
and where it goes in our tree, with `exclude` globs for files we leave out
(for example the FreeRTOS heap implementations we do not build). `update`
takes the new release's file list from these rules, so files and folders WCH
adds come along and files WCH removes go. If WCH moves the example, `update`
stops and names the folders it found; fix the rule and run it again.

## Checking

```
python tools/wch_vendor.py check            # all series
python tools/wch_vendor.py check ch32v30x   # one
```

`check` rebuilds each series from its tag plus its patches and compares with
the working tree. It fails if any file was edited without a patch.

## Changing a vendor file

1. Edit the file.
2. `python tools/wch_vendor.py record <series> [file...] -m "why"` saves the
   change as the series' next patch. One patch per concern.
3. `python tools/wch_vendor.py check <series>` must pass.
4. Add the patch to `docs/INVENTORY.md`.

## Updating a series to a new WCH release

1. Find the release in `github.com/openwch/<chip>`; use the same commit as
   framework-wch-noneos-sdk, so that the SDK and the RTOS ports match.
2. `python tools/wch_vendor.py update <series> <commit> <version>`. It takes
   the file list from the mirror rules, updates `vendor/manifest.json`,
   creates the tag `wch/<series>/<version>`, and rebases our patches onto the
   new release (`git am` onto the old tag, `git rebase --onto` the new one).
   A patch that WCH made unnecessary is dropped. On a conflict the tool stops
   and names the scratch repository: resolve there, `git add`,
   `git rebase --continue` (or `--skip`), then `update <series> --resume <repo>`.
3. Read `git diff wch/<series>/<old> wch/<series>/<new>`, `check`, build the
   platform's FreeRTOS examples, commit, and push the tag.

## Adding a series

Add an entry to `vendor/manifest.json` with `source`, `version`, `tag` and
`mirror` rules, then `resolve <series>` (fills in the file list), `tag <series>`
and `apply <series>`. The platform builds `FreeRTOS_<series>` for boards whose
`build.spl_series` is `<series>`.

## Normalisation

WCH ships GBK and CRLF. Baselines are converted to UTF-8 and LF before
anything else, so patches never contain encoding or line-ending changes.
`.gitattributes` keeps it that way.
