# 回归测试结果 (2026-12-13 17:35:30)

- python 3.12.10
- cryptography 51.0.1
- 总用例: 15, 通过: 15, 失败: 0

| 用例 | 结果 | 详情 |
|---|---|---|
| sign+verify size=0 | PASS | sign_rc=0 verify_rc=0 |
| sign+verify size=1 | PASS | sign_rc=0 verify_rc=0 |
| sign+verify size=65535 | PASS | sign_rc=0 verify_rc=0 |
| sign+verify size=65536 | PASS | sign_rc=0 verify_rc=0 |
| sign+verify size=65537 | PASS | sign_rc=0 verify_rc=0 |
| sign+verify size=131195 | PASS | sign_rc=0 verify_rc=0 |
| reject truncated | PASS | rc=1 crash=False |
| reject bad_magic | PASS | rc=1 crash=False |
| reject bad_version | PASS | rc=1 crash=False |
| reject bad_siglen | PASS | rc=1 crash=False |
| reject bad_crcCount | PASS | rc=1 crash=False |
| reject empty | PASS | rc=1 crash=False |
| reject pak-modified-after-sign | PASS | rc=1 |
| apply_patch idempotence-guard | PASS | first=0 second=1 |
| apply_patch equals final10 | PASS | 021CF462D980659F... |
