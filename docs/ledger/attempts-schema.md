# The attempts ledger

`attempts.tsv` has one row for every function that matched and for every try that did not.
Rows are only added, at the end, with `python tools/record_attempt.py`; a function may have
several, because a match can follow a failed try. `python tools/validate_attempts.py` checks
them, and with `--base origin/main` also that no earlier row was changed or lost.

| Column | Meaning |
| --- | --- |
| `addr` | Address of the function in the European game, as `0x02001234`. |
| `module` | `main`, `itcm`, `dtcm` or an overlay such as `ov003`. |
| `text_size` | Size in bytes, from `symbols.txt`. |
| `tier` | The compiler that came closest, such as `1.2/sp2p3`. |
| `shape` | What kind of code it is, in a few words; may be empty. |
| `result` | `shipped` (it matched), `parked` (it did not) or `not-attempted`. |
| `match_pct` | Best result in per cent, or `unknown`. `shipped` is always 100. |
| `park_class` | What kept it from matching; empty for a match. |
| `park_family` | A wider group for `park_class`; may be empty. |
| `brief` | The round or batch. |
| `attempts` | How many drafts were compiled; empty when nobody counted. |

`merged-functions.tsv` is needed only when a function's boundary is corrected after a failed
try was recorded. It lists the pieces as they were (`module`, `addr`, `text_size`) and the
function they belong to now (`merged_into`). A parked row keeps its old size only for a listed
piece, and the pieces of a function must cover it exactly.
