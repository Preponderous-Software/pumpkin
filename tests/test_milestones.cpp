// The play milestones the browser game announces: each one once, at the edit
// that reaches it, and none for a carving that was loaded.
#include <string>
#include <vector>

#include "carve/milestones.h"
#include "check.h"

using namespace pumpkin;

int main() {
    using L = std::vector<std::string>;
    Editor e;
    Milestones milestones;
    L said;
    bool dark = false;
    unsigned loaded = 0;
    const auto watch = [&] {
        milestones.watch(milestonesReached(e, dark, loaded), [&](const char* id) { said.push_back(id); });
    };
    watch();
    dark = true;  // an uncut pumpkin with its candle lit is nothing yet
    watch();
    CHECK(said.empty());
    dark = false;
    e.addStamp(static_cast<Shape>(0));
    watch();
    CHECK(said == L{"first-cut"});
    e.addStamp(static_cast<Shape>(0));
    watch();
    CHECK(said.size() == 1);
    e.addStamp(static_cast<Shape>(0));
    watch();
    CHECK(said == (L{"first-cut", "face-made"}));
    dark = true;
    watch();
    watch();
    CHECK(said == (L{"first-cut", "face-made", "candle-lit"}));

    // A shared pumpkin, opened lit, is not the visitor's carving.
    const Carving shared = e.carving();
    Editor other;
    Milestones visitor;
    L theirs;
    other.load(shared);
    loaded = other.revision();
    visitor.start(milestonesReached(other, false, loaded));
    visitor.watch(milestonesReached(other, true, loaded), [&](const char* id) { theirs.push_back(id); });
    CHECK(theirs.empty());
    // Once they have changed it, lighting it is theirs.
    other.undo();
    other.addStamp(static_cast<Shape>(0));
    visitor.watch(milestonesReached(other, true, loaded), [&](const char* id) { theirs.push_back(id); });
    CHECK(theirs == L{"candle-lit"});
    TEST_MAIN_END();
}
