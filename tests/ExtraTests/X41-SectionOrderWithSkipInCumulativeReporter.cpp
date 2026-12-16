//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Test that the cumulative reporter base builds the correct section tree
 * when a test case is exited early from inside of nested sections.
 *
 * This is done through a custom reporter that writes out the tree of
 * sections as a single line, and checking that the output has each
 * section only once, and with the right parent.
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/reporters/catch_reporter_cumulative_base.hpp>
#include <catch2/reporters/catch_reporter_registrars.hpp>

#include <iostream>
#include <string>

class SectionTreeReporter final : public Catch::CumulativeReporterBase {

public:
    SectionTreeReporter( Catch::ReporterConfig&& _config ):
        CumulativeReporterBase( CATCH_MOVE( _config ) ) {}

    static std::string getDescription() {
        return "Custom reporter for testing cumulative reporter base";
    }

    void testRunEndedCumulative() override;
};

CATCH_REGISTER_REPORTER( "sectionTreeReporter", SectionTreeReporter )

TEST_CASE( "Scenario" ) {
    SECTION( "Given" ) {
        SECTION( "When A" ) { SUCCEED(); }
        SECTION( "When B" ) { SKIP(); }
        SECTION( "When C" ) { SUCCEED(); }
    }
}

namespace {
    void printTree( Catch::CumulativeReporterBase::SectionNode const& node ) {
        std::cout << node.stats.sectionInfo.name;
        if ( !node.childSections.empty() ) {
            std::cout << '{';
            bool first = true;
            for ( auto const& child : node.childSections ) {
                if ( !first ) { std::cout << ','; }
                first = false;
                printTree( *child );
            }
            std::cout << '}';
        }
    }
} // namespace

void SectionTreeReporter::testRunEndedCumulative() {
    for ( auto const& testCase : m_testRun->children ) {
        for ( auto const& rootSection : testCase->children ) {
            printTree( *rootSection );
            std::cout << '\n';
        }
    }
}
