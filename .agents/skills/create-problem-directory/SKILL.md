---
name: create-problem-directory
description: Create or initialize competitive-programming problem directories in this ACM repository, including algorithm placement, contest placement, starter code, statements, and samples. Use when the user asks to add a problem, create a problem folder, prepare a contest problem, or scaffold files before solving; do not use for reorganizing existing problem archives.
---

# Create Problem Directory

Create the smallest correct problem workspace while preserving this repository's organization and the user's explicit choices.

The user's instructions take precedence over this skill. Treat repository conventions as defaults, not permission to rename, move, or rewrite unrelated content.

## Establish Context

1. Resolve the repository root with `git rev-parse --show-toplevel` when Git is available.
2. Read the applicable `AGENTS.md` files, then the root `README.md`. Read `MERGE_PLAN.md` only when classification or contest placement remains unclear, and `template/README.md` only when selecting starter code or coding style.
3. Reuse every explicit input from the user: destination, problem kind, OJ and ID, title, contest, problem label, core algorithm, language, statement, samples, and requested filenames.
4. Ask one concise question only when missing information would materially change the target path or overwrite decision. Otherwise make the narrowest reversible assumption and report it.

Do not browse for a problem statement merely because an OJ ID is present. Fetch a page only when the user supplies a URL, asks for retrieval, or the task otherwise clearly requires current external content.

## Choose Placement

First decide whether the item is a standalone problem or part of a multi-problem event.

### Standalone Problem

- Place it under the most specific known algorithm leaf, such as `graph/shortest-path/dijkstra/` or `data-structure/segment-tree/`.
- Prefer the user's stated core algorithm. If it is not stated and source or a solution is available, inspect the state definition, core loops, and data representation before classifying.
- Use the domain's `basic/` leaf only when the problem cannot be classified more specifically with the available evidence.
- Never create a long-lived `misc/` directory and never infer the algorithm from the OJ name or title alone.
- Default directory name: `[OJ-ID] Problem Name`. Omit unavailable parts, do not repeat an ID already present in the title, trim surrounding whitespace, replace path separators and control characters with safe separators, and preserve meaningful Chinese text and punctuation.

### Contest, VP, or Simulation

- Keep the event together under `contest/<official event name>/`; do not split its problems into algorithm directories.
- Follow the existing event layout. When the event stores problems as files, create the requested lowercase label such as `a.cpp` directly in the event directory. Create a nested per-problem directory only when the surrounding event already uses that layout or the user explicitly requests one.
- Do not silently invent a contest name or problem label when either determines the path.

An explicit destination from the user overrides inferred classification after checking that it remains inside the authorized workspace.

## Preflight the Target

Before writing:

1. Resolve and display internally the exact target path; reject path traversal or a target outside the authorized workspace.
2. Inspect the target and its parent without changing them.
3. If the target does not exist, create it.
4. If it exists and is empty, reuse it.
5. If it contains files, do not overwrite, delete, or rename anything. Add only unambiguous missing files requested by the user; otherwise stop and report the collision.

Do not move an existing problem merely to satisfy a newly inferred category. Reorganization is outside this skill's scope unless the user explicitly requests it.

## Create Files

Create only files supported by the supplied material or normal repository workflow:

- Starter solution: default to `a.cpp` for a standalone problem. Copy `template/template.cpp` byte-for-byte when available; otherwise create a minimal C++23 skeleton matching nearby files. For contests, use the requested problem label or the local event convention.
- User code: when code is supplied, preserve it instead of replacing it with the starter template.
- Statement: when complete statement content is supplied or retrieved, save it as `problem.md` unless the user or neighboring directory specifies another name. Preserve the substantive content and normalize only line endings and the final newline.
- One sample pair: default to `a.in` and `a.out` for a standalone problem. In a contest file layout, use the problem label, such as `a.in` and `a.out`.
- Multiple sample pairs: use `1.in`/`1.out`, `2.in`/`2.out`, and so on unless the local directory has an established scheme.
- Partial samples: create only the available side and explicitly report the missing input or output. Do not create empty sample files to imply successful extraction.
- Extra files: create brute force, generator, checker, notes, or alternate solutions only when requested or supplied. Prefer descriptive names such as `brute.cpp`, `gen.cpp`, `check.cpp`, and `sol2.cpp`.

When extracting Markdown samples, associate input and output blocks by their heading or ordinal rather than by a broad regular expression. Preserve whitespace inside fenced blocks, remove only the surrounding fence, and verify that each extracted pair matches the visible statement.

## Verify

After writing:

1. List the target files and confirm every path is inside the intended problem or contest directory.
2. Compare a copied starter against `template/template.cpp` when that template was used.
3. Confirm statement and sample files are UTF-8 text with a final newline and are not empty unless emptiness was explicitly supplied.
4. Check `git status --short` for the created paths. Never stage or commit unless the user asks.
5. Do not compile an untouched starter solely to prove initialization. If supplied code is compiled, write the binary to a temporary path so a tracked `.out` sample is never overwritten.

## Report

Return the created path, the files created or reused, the placement rationale, any assumptions, and any unavailable statement or sample data. Keep the report concise, but make collisions and skipped files explicit.
