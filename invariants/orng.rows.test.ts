import assert from "node:assert/strict";
import { describe, it } from "node:test";
import { openJob, openJobCount, requestrandBody, resolveJob } from "./orng.ts";

const ctx = {
  self: "dappcontract",
  dapp: "dappcontract",
  caller: "orng.wax",
  orng: "orng.wax",
  jobId: 1n,
};

describe("a resolved row still uses a seat", () => {
  it("refuses a 33rd row after one resolve, and the signing word is exactly 64 hex", () => {
    let jobs = [];
    for (let i = 1; i <= 32; i++) jobs = openJob(jobs, BigInt(i), "alice", "w");
    jobs = resolveJob(jobs, ctx);
    assert.equal(openJobCount(jobs), 31);
    assert.equal(jobs.length, 32);
    assert.throws(() => openJob(jobs, 33n, "alice", "w"), /too many open jobs/);
    assert.throws(() => requestrandBody("dappcontract", 1n, "a".repeat(63)), /64 hex/);
    assert.throws(() => requestrandBody("dappcontract", 1n, "a".repeat(65)), /64 hex/);
    const body = requestrandBody("dappcontract", 1n, "A".repeat(64));
    assert.equal(body.data.signing_value, "a".repeat(64));
  });
});
