# Adversarial review — Erdős #460

- Truncation d<n and both conventions implemented separately; rough sum
  is identical in both (checked n<=300 literally; total=proper+rough all rows).
- The q<=d conflict shortcut is proved in the code header and validated
  against the literal pairwise-gcd definition for n<=300.
- m=n-d=1 classified rough (no prime divisor); d=1 always rough.
- Negative control: mutated proper sum detected.

Clean-copy test: the package was copied to a fresh directory, hashes checked
against SHA256SUMS, and verify.py rerun there (see batch record).
