// Play milestones: how far a player has got, in the order they are met. The
// carving code knows nothing about them; the browser game watches the editor and tells
// the arcade's page about each one once (app/web_main.cpp). Putting one on the porch is
// the page's own (web/shell.html).
#pragma once

#include "carve/editor.h"

namespace pumpkin {

constexpr const char* kMilestoneIds[] = {"first-cut", "face-made", "candle-lit"};

// The ones reached: bit i for kMilestoneIds[i]. `candle` is whether the carve
// view is dark; `loaded` is the editor's revision when a carving was last
// loaded (0 for none), so lighting somebody's shared pumpkin does not count.
// Three pieces make a face: two eyes and a mouth.
inline unsigned milestonesReached(const Editor& e, bool candle, unsigned loaded = 0) {
    const bool reached[] = {
        !e.carving().ops.empty(),
        e.carving().ops.size() >= 3,
        e.revision() != loaded && candle && !e.carving().ops.empty()};
    unsigned bits = 0, bit = 1;
    for (bool r : reached) {
        if (r) bits |= bit;
        bit <<= 1;
    }
    return bits;
}

class Milestones {
public:
    // What a loaded carving (a link, the porch) already has was not cut now.
    void start(unsigned reached) { announced_ |= reached; }
    // Calls announce(id) for each milestone reached for the first time.
    template <class Announce>
    void watch(unsigned reached, Announce announce) {
        const unsigned fresh = reached & ~announced_;
        announced_ |= reached;
        unsigned bit = 1;
        for (const char* id : kMilestoneIds) {
            if (fresh & bit) announce(id);
            bit <<= 1;
        }
    }

private:
    unsigned announced_ = 0;
};

}  // namespace pumpkin
