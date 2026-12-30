#include <eosio/action.hpp>
#include <eosio/crypto.hpp>
#include <eosio/eosio.hpp>
#include <eosio/system.hpp>
#include <string>
#include <tuple>

using namespace eosio;

/**
 * Educational WAX ORNG (orng.wax) VRF starter contract for WAX / Antelope.
 *
 * Teaches:
 * - Pending RNG job table keyed by assoc_id with single-resolution idempotency
 * - Dispatching inline orng.wax::requestrand(assoc_id, signing_value, get_self())
 * - Strict oracle authentication: only orng.wax can fulfill a job via receiverand / randnotify
 * - Matching randomness to value: use orng.wax VRF for value-bearing drops and games on WAX
 * - RAM hygiene: user pays RAM on request() and can reclaim it via clearjob() once resolved
 *
 * Educational example — not deployed on mainnet and not audited.
 */
CONTRACT px_orng_v3_starter : public contract {
public:
    using contract::contract;

    static constexpr name ORNG_CONTRACT = "orng.wax"_n;

    struct [[eosio::table]] job_row {
        uint64_t assoc_id = 0;
        name player;
        uint64_t signing_value = 0;
        uint32_t requested_at = 0;
        bool resolved = false;
        checksum256 random_value{};

        uint64_t primary_key() const { return assoc_id; }
    };

    using jobs_table = multi_index<"jobs"_n, job_row>;

    // Player creates a pending RNG job (paying RAM) and requests VRF randomness from orng.wax.
    [[eosio::action]]
    void request(uint64_t assoc_id, const name& player, uint64_t signing_value) {
        require_auth(player);
        check(signing_value > 0, "signing_value must be non-zero");

        jobs_table jobs(get_self(), get_self().value);
        check(jobs.find(assoc_id) == jobs.end(), "assoc_id already exists");

        jobs.emplace(player, [&](auto& j) {
            j.assoc_id = assoc_id;
            j.player = player;
            j.signing_value = signing_value;
            j.requested_at = current_time_point().sec_since_epoch();
            j.resolved = false;
        });

        action(
            permission_level{get_self(), "active"_n},
            ORNG_CONTRACT,
            "requestrand"_n,
            std::make_tuple(assoc_id, signing_value, get_self())
        ).send();
    }

    // Standard orng.wax callback action: strictly requires orng.wax authority and resolves once.
    [[eosio::action]]
    void receiverand(uint64_t assoc_id, const checksum256& random_value) {
        require_auth(ORNG_CONTRACT);
        resolve_once(assoc_id, random_value);
    }

    // ORNG v3 notification handler: strictly verifies get_first_receiver() == orng.wax and dapp == get_self().
    [[eosio::on_notify("orng.wax::randnotify")]]
    void on_randnotify(const name& dapp, uint64_t assoc_id, const checksum256& random_value) {
        check(get_first_receiver() == ORNG_CONTRACT, "unexpected oracle contract");
        if (dapp != get_self()) return;
        resolve_once(assoc_id, random_value);
    }

    // Reclaim RAM once a job has been resolved.
    [[eosio::action]]
    void clearjob(uint64_t assoc_id) {
        jobs_table jobs(get_self(), get_self().value);
        auto it = jobs.find(assoc_id);
        check(it != jobs.end(), "job not found");
        check(it->resolved, "cannot clear unresolved job");
        check(has_auth(it->player) || has_auth(get_self()), "requires player or contract authority");
        jobs.erase(it);
    }

private:
    void resolve_once(uint64_t assoc_id, const checksum256& random_value) {
        jobs_table jobs(get_self(), get_self().value);
        auto it = jobs.find(assoc_id);
        check(it != jobs.end(), "unknown assoc_id");
        check(!it->resolved, "job already resolved");

        jobs.modify(it, same_payer, [&](auto& j) {
            j.resolved = true;
            j.random_value = random_value;
        });
    }
};
