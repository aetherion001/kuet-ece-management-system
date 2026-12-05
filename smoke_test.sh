#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
tmp_bin="${TMPDIR:-/tmp}/kuet_ece_management_smoke_test"
g++ -std=c++17 -Wall -Wextra -Wpedantic kuet_ece_management.cpp -o "$tmp_bin"
output="$(printf '20\n21\n0\n' | "$tmp_bin")"
grep -q 'Loaded 0 students and 23 KUET ECE faculty records.' <<< "$output"
grep -q 'Student records: 0' <<< "$output"
grep -q 'Runtime polymorphism via vector<unique_ptr<Person>>' <<< "$output"
echo 'Smoke test passed: clean starter data, faculty loading, summary and OOP demo.'
