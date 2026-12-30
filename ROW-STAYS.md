# A resolved row still uses a seat

This table caps the array at `32` rows. Resolving a job does not remove the row.

| Step | Rows | Still unresolved |
| --- | --- | --- |
| 32 jobs opened | `32` | `32` |
| job `1` resolved | `32` | `31` |
| job `33` opened | refused | `31` |

The error says `too many open jobs`, but the check is the length of the whole array. A resolved job still counts.

`requestrand` wants a signing word of exactly `64` hex characters. `63` and `65` are refused. Upper case is stored as lower case. The body is not sent.

This file does not call `orng.wax`.
