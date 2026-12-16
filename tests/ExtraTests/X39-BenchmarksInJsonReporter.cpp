
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Test cases used to check that the JSON reporter reports benchmarks.
 *
 * The output of the JSON reporter is checked by an external script,
 * `tests/TestScripts/testJsonBenchmarks.py`.
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>

TEST_CASE( "Successful benchmarks" ) {
    int i = 0;
    REQUIRE( i == 0 );
    BENCHMARK( "first" ) { return ++i; };
    SECTION( "nested" ) {
        BENCHMARK( "second" ) { return ++i; };
    }
    REQUIRE( i != 0 );
}

TEST_CASE( "Failing benchmark" ) {
    BENCHMARK( "failing" ) {
        throw "just a plain literal";
    };
}
