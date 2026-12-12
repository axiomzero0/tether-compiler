# Security Policy

**Scope:** the Tether compiler (`tetherc`), its libraries, and the repository
tooling. The security posture follows the threat model below; the unsafe-code
audit is the normative inventory for every construct that leaves the safe
subset.

## Reporting

Report suspected vulnerabilities in the compiler through the repository's
issue tracker with the `security` label. Include the input source that
reproduces the behavior and the exact `tetherc` invocation. Do not report
crashes on malicious input as vulnerabilities unless they cross a trust
boundary defined below: the compiler treats its *inputs as untrusted data* and
a clean, named diagnostic is the contract for every malformed input.

## Compilation units

- `tetherc` and the libraries under `hot/`, `cold/`, `include/` are the
  compiler product.
- `tools/cep_lint` is developer tooling; it reads repository sources and its
  findings gate the build, but it never runs untrusted code.
- `scripts/` are operator scripts; `setup-llvm-23.sh` needs elevated
  privileges only for the apt route and fails closed when the pin check does
  not match.
