# Collaboration Charter - COME5101 Computer Graphics

> Fill every `<...>`. Keep this file current: it is evidence of fair contribution.

## 1. Team roster
| # | Full name | Matricule | GitHub | Email | Primary task | Secondary task | Role |
|---|---|---|---|---|---|---|---|
| 1 | <name> | <id> | @<user> | <mail> | Task 1 | Task 6 | Coordinator |
| 2 | <name> | <id> | @<user> | <mail> | Task 1 | Docs | Docs lead |
| 3 | <name> | <id> | @<user> | <mail> | Task 2 | Task 4 | Algorithms |
| 4 | Khan Penn Promise | Uba23E0246 | @KhanPromiseP | khanpennpromise@gmail.com | Task 3 | | Tester |
| 5 | <name> | <id> | @<user> | <mail> | Task 3 | | Patterns |
| 6 | <name> | <id> | @<user> | <mail> | Task 4 | | Scene lead |
| 7 | <name> | <id> | @<user> | <mail> | Task 4 | | Visuals |
| 8 | Darael Eri Gaddiel | Uba23E0226 | @daraeleri | daraeleri@gmail.com | Task 5 | | Clipping |
| 9 | Mfonfu Wesley Bikoma | Uba23E0265 | @mfonfuwesley | mfonfuwesley@gmail.com | Task 5 | | Clipping |
| 10 | <name> | <id> | @<user> | <mail> | Task 5 | | Viewer |
| 11 | <name> | <id> | @<user> | <mail> | Task 6 | | Plotter / Report |

## 2. Task ownership & review rotation
| Task | Folder | Owners | Reviewer (not an owner) | Status | PR link |
|---|---|---|---|---|---|
| 1 | `task1_styled_lines` | #1, #2 | #4 | ✓ | |
| 2 | `task2_ellipses` | #3 | #5 | ☐ | |
| 3 | `task3_filling` | #4, #5 | #6 | ☐ | |
| 4 | `task4_transformations` | #6, #7 | #8 | ☐ | |
| 5 | `task5_clipping` | #8, #9 | #10 | - | |
| 6 | `task6_plotter` | #10 | #1 | ☐ | |

## 3. Git workflow

### Branch naming
One branch per piece of work, always cut from an up-to-date `main`:

```
<type>/task<N>_<short_topic>
```

| Type | Use for | Example |
|---|---|---|
| `feature` | new algorithm, drawing function or demo | `feature/task1_styled_lines` |
| `fix` | a bug in code that already exists | `fix/task3_boundary_fill_gap` |
| `test` | test cases only | `test/task2_ellipse_rotation` |
| `docs` | README, pseudocode, report | `docs/task6_plotter_readme` |
| `chore` | build files, scripts, tooling | `chore/makefile_windows` |

Rules:
* The task part is `task<N>` followed by the folder name, exactly as it is on disk:
  `task1_styled_lines`, `task2_ellipses`, `task3_filling`, `task4_transformations`,
  `task5_clipping`, `task6_plotter` - e.g. `feature/task4_transformations_solar_system`.
* Lowercase only, words joined by `_`, no spaces, no names, no `wip`.
* Keep it short but specific (about 40 characters); one topic per branch, one PR per branch.
* Shared work that touches several tasks: say so in the PR title, e.g.
  `feature/task1_styled_lines_shared_canvas`.

### Commits
`type(taskN): message` with types `feat fix test docs refactor chore`, e.g.

```
feat(task1): add thick line spans for y-major lines
test(task1): check the (5,5)-(17,12) decision parameters
```

* Present tense, one idea per commit.
* Mention the task number, never push to `main`.
* Merge `main` into your branch before opening the PR so the diff is only yours.

### Pull requests
* `main` is protected: merge by pull request only, one approving review from someone else.
* An owner of another task reviews; the reviewer must be able to run and explain the change.
* Before opening a PR: `make test` and `make check-rules` must pass
  (`./play.sh <task>` is the quick local check).

## 4. Pull-request checklist
- [ ] branch named `<type>/task<N>_<topic>` · [ ] `make test` passes · [ ] `make check-rules` passes (no built-in drawing calls)
- [ ] code builds with `make` and images regenerate in `<task>/output/` · [ ] README / pseudocode updated
- [ ] author can explain every line · [ ] reviewer (not the author) assigned

## 5. Meeting log
| Date | Attendees | Agenda | Decisions | Actions (owner, due) |
|---|---|---|---|---|
| <date> | | Kick-off | | |

## 6. Decision log
| Date | Decision | Why | Who |
|---|---|---|---|
| | One `main` branch, one task folder per task | keeps each owner's work separate and reviewable | |

## 7. Risk log
| Risk | Likelihood | Impact | Mitigation | Owner |
|---|---|---|---|---|
| `make` / `gcc` missing on a machine | M | M | MSYS2 UCRT64 toolchain (see task README); build with `make` or compile the documented command | #1 |
| shared code (`canvas.c`, `canvas.h`) edited without telling others | M | H | announce in the group chat, PR reviewed by a second task owner | #2 |
| member cannot explain code | M | H | peer walkthrough before merge | all |
| branch chaos at submission time | M | M | branch naming rule in section 3, merge small PRs weekly | #1 |

## 8. Understanding sessions (viva prep)
Each owner explains their task to the group; record date and who asked questions.
| Task | Presenter | Date | Questions asked | Passed |
|---|---|---|---|---|
| 1 | | | | ☐ |
| 3 | Khan Penn Promise | | | ☐ |

## 9. Contribution log
Run `scripts/contribution_stats.sh` and paste output here, plus non-code work (report, testing, design).
| Member | Commits | Lines +/- | Non-code contribution | Share % |
|---|---|---|---|---|
| Khan Penn Promise | 10 | +784 / -21 | Task 3 implementation, tests, write-up (README) and output images | |

## 10. Integrity statement
We confirm that the graphics library was used only to set pixels, display and save images;
that every line, circle, fill, clip and plot in this project is our own code;
that tools including AI assistants were used as permitted by the course; and that each
member can explain the code of their task.

## 11. Sign-off
| Member | GitHub | Date | Signature |
|---|---|---|---|
| Khan Penn Promise | @KhanPromiseP | | |
