# A job table that resolves once

> **Domain:** WAX ORNG (`orng.wax`) starter  
> **Sources:** [SOURCES.md](SOURCES.md)  
> **Catalog:** `px-contract-examples-vault` (private index; not this public course)  
> **Path:** `px-contract-examples-vault` (private index; not this public course)

A resolved job still uses a seat. After `32` rows, resolving one leaves `31` unresolved and the 33rd id is still refused. A signing word must be exactly `64` hex characters. [ROW-STAYS.md](ROW-STAYS.md).

**Goal:** Teach a pending job and the callback gates around it: `dapp` must equal `self`, the caller must be the configured oracle, and a job resolves **once**.

**Code under test:** `npm test` (unit + multi-job composition). Does not call `orng.wax`, spend RNG credits, or produce wasm. `requestrandBody` builds an unsigned action shape — it does not broadcast.

**Official service:** [wax-orng](https://github.com/worldwide-asset-exchange/wax-orng). **Sample:** [RNG smart contract tutorial](https://docs.wax.io/build/tutorials/create-wax-rng-smart-contract/rng_sample).

## Learning materials

| Doc | Role |
| --- | --- |
| [EDUCATION.md](EDUCATION.md) | Beginner → masterclass |
| [WORKED-EXAMPLES.md](WORKED-EXAMPLES.md) | Concrete sequences |
| [TIPS.md](TIPS.md) | Integration checklist |
| [SECURITY.md](SECURITY.md) | Callback threat model |
| [SOURCES.md](SOURCES.md) | Official + related labs |

## Learning outcomes

- Why a notify that is not addressed to this contract must be ignored.
- Why a random account must not mark a job resolved.
- Why a second callback on the same id is a double-pay without a resolved flag.
- Why an unsigned action body is a teaching shape, not proof the oracle was asked.

## What is true (executed)

| Rule | Result |
| --- | --- |
| `openJob([], 1n, "alice", "wager-1")` | one job, `resolved` false |
| Same id opened again | `job id already open` |
| Notify with matching self/dapp/orng | resolves owner `alice` |
| Wrong dapp / wrong caller | refused; job stays unresolved |
| Second resolve | `job already resolved` |
| Two concurrent jobs | resolve independently |
| `requestrandBody` with 64 hex | unsigned `orng.wax::requestrand` shape |

## Live path, not shipped

```
openJob → canHandleNotify → resolveJob   [tested]
requestrandBody (object only)           [tested]
    → broadcast requestrand                [not in this repo]
    → on_notify from orng.wax               [not in this repo]
    → payout                                [not in this repo]
```

## Related

- [px-orng-dual-callback-idempotent](https://github.com/pixel-journey/px-orng-dual-callback-idempotent)
- [px-orng-legacy-receiverand-adapter](https://github.com/pixel-journey/px-orng-legacy-receiverand-adapter)
- [px-invariant-kit](https://github.com/pixel-journey/px-invariant-kit)

```bash
npm test
```

MIT — Pixel Journey


## C++ Smart Contract (`contracts/src/px_orng_v3_starter.cpp`)

This repository now includes a compiling Antelope / WAX C++17 contract (`px_orng_v3_starter`) built deterministically in CI via `waxteam/cdt:v5.0.3wax02-v4.1.0`.

- **Status**: Educational example — not deployed on WAX mainnet and not audited.

### Actions & Callback Gates

- `request(assoc_id, player, signing_value)`: Player pays RAM to insert a pending job row and dispatches inline `orng.wax::requestrand(assoc_id, signing_value, get_self())`.
- `receiverand(assoc_id, random_value)`: Enforces `require_auth("orng.wax"_n)` and resolves the job once.
- `on_randnotify(dapp, assoc_id, random_value)` (`[[eosio::on_notify("orng.wax::randnotify")]]`): Verifies `get_first_receiver() == "orng.wax"_n` and `dapp == get_self()`, sharing the same idempotent `resolve_once` gate.
- `clearjob(assoc_id)`: Reclaims RAM once a job is resolved.

### Common Misconceptions

- **"Any account can call `receiverand` if it knows `assoc_id`."** Only if you forget `require_auth("orng.wax"_n)`! Missing oracle auth lets any attacker spoof a winning `random_value`.
- **"Using `current_time_point()` or transaction ID is good enough for value-bearing drops."** False. Block producers and callers can bias or grind those inputs; always use `orng.wax` VRF for value-bearing drops on WAX.

### Read More

- [WAX RNG (`orng.wax`) Smart Contract Tutorial](https://docs.wax.io/build/tutorials/create-wax-rng-smart-contract/rng_sample)
- [WAX ORNG Repository](https://github.com/worldwide-asset-exchange/wax-orng)
