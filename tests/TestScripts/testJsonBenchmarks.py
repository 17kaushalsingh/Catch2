#!/usr/bin/env python3

#              Copyright Catch2 Authors
# Distributed under the Boost Software License, Version 1.0.
#   (See accompanying file LICENSE.txt or copy at
#        https://www.boost.org/LICENSE_1_0.txt)

# SPDX-License-Identifier: BSL-1.0

"""
This test script verifies that the JSON reporter reports benchmarks, and
that the output stays valid JSON when a benchmark succeeds or fails.
"""

import json
import subprocess
import sys

from typing import Any, Dict, List


def run_test_binary(test_exe: str, test_name: str) -> Any:
    cmd = [test_exe, '--reporter', 'json', test_name]
    ret = subprocess.run(cmd,
                         stdout = subprocess.PIPE,
                         stderr = subprocess.PIPE,
                         timeout = 60,
                         universal_newlines = True)
    return ret.returncode, json.loads(ret.stdout)


def find_benchmarks(node: Any) -> List[Dict[str, Any]]:
    """Collects all benchmark objects, in the order they were reported."""
    found = []
    if isinstance(node, dict):
        if node.get('kind') == 'benchmark':
            found.append(node)
        for value in node.values():
            found.extend(find_benchmarks(value))
    elif isinstance(node, list):
        for value in node:
            found.extend(find_benchmarks(value))
    return found


def check_estimate(estimate: Dict[str, Any]) -> None:
    assert set(estimate) == {'value', 'lower-bound', 'upper-bound', 'confidence-interval'}, estimate
    assert estimate['confidence-interval'] == 0.95, estimate


def check_successful_benchmarks(test_exe: str) -> None:
    returncode, output = run_test_binary(test_exe, 'Successful benchmarks')
    assert returncode == 0, 'Unexpected return code {}'.format(returncode)

    benchmarks = find_benchmarks(output)
    assert [b['name'] for b in benchmarks] == ['first', 'second'], benchmarks

    for benchmark in benchmarks:
        assert 'error' not in benchmark, benchmark
        assert benchmark['samples'] == 100, benchmark
        assert benchmark['resamples'] == 100000, benchmark
        assert benchmark['iterations'] > 0, benchmark
        for key in ('clock-resolution', 'clock-cost', 'estimated-duration'):
            assert benchmark[key] > 0, (key, benchmark)
        check_estimate(benchmark['mean'])
        check_estimate(benchmark['standard-deviation'])
        outliers = benchmark['outliers']
        assert set(outliers) == {'variance', 'low-mild', 'low-severe', 'high-mild', 'high-severe'}, outliers


def check_failing_benchmark(test_exe: str) -> None:
    returncode, output = run_test_binary(test_exe, 'Failing benchmark')
    assert returncode != 0, 'The failing benchmark should fail the test run'

    benchmarks = find_benchmarks(output)
    assert len(benchmarks) == 1, benchmarks
    assert benchmarks[0]['name'] == 'failing', benchmarks
    assert 'just a plain literal' in benchmarks[0]['error'], benchmarks
    assert 'mean' not in benchmarks[0], benchmarks


def main():
    test_exe, = sys.argv[1:]
    check_successful_benchmarks(test_exe)
    check_failing_benchmark(test_exe)


if __name__ == '__main__':
    sys.exit(main())
