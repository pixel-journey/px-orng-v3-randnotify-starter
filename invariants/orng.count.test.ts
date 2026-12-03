import { describe, it } from "node:test";
import assert from "node:assert/strict";
import { openJob, openJobCount, resolveJob } from "./orng.ts";

describe("openJobCount", () => {
  it("is 1 after open and 0 after resolve", () => {
    let jobs = openJob([], 1n, "alice", "roll");
    assert.equal(openJobCount(jobs), 1);
    jobs = resolveJob(jobs, {
      self: "pxrngdapp",
      dapp: "pxrngdapp",
      caller: "orng.wax",
      orng: "orng.wax",
      jobId: 1n,
    });
    assert.equal(openJobCount(jobs), 0);
  });
});
