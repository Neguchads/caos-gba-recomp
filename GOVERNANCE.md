# Governance

Development is the integration branch; master is the existing publication branch. Use scoped topic branches, PRs and review, no direct release-branch writes. Require evidence appropriate to each claim: ROM-free host tests do not certify gameplay. A solo maintainer can record a review limitation and compensating tests; never claim independent review when none occurred. A release requires independent review of high-risk changes, dependency/license clearance and all mandatory gates in docs/DEFINITIVE_RELEASE.md. GitHub branch protection is an administrative control and has not been configured by this document.

No ROMs, BIOS dumps, generated game code, extracted game assets, personal saves or secret material may be uploaded. Use English documentation and update ROADMAP.md and HANDOFF.md with each integration.

## Branch lifecycle

See [branch strategy](docs/BRANCH_STRATEGY.md). The PR routing gate checks the actual merge diff; permanent branches are never cleanup targets. Administrative settings require maintainer action.


## Chad Branch Governance v1.0

Apply [the portfolio lifecycle](docs/BRANCHES.md) with existing CAOS branch strategy and stricter publication/runtime gates unchanged.
