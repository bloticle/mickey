// DOL 0x8049B5E8..0x8049B704. Type and field names are provisional.
struct Range {
    unsigned minimum, maximum;
};

struct RangeStats {
    unsigned char unknown[0x10];
    Range ranges[4];
    unsigned flags;
};

extern "C" {
unsigned fn_8049B5E8(const RangeStats* stats) { return stats->ranges[0].minimum; }
unsigned fn_8049B5F0(const RangeStats* stats) { return stats->ranges[0].maximum; }
unsigned fn_8049B5F8(const RangeStats* stats) { return stats->ranges[1].minimum; }
unsigned fn_8049B600(const RangeStats* stats) { return stats->ranges[1].maximum; }
unsigned fn_8049B608(const RangeStats* stats) { return stats->ranges[2].minimum; }
unsigned fn_8049B610(const RangeStats* stats) { return stats->ranges[2].maximum; }
unsigned fn_8049B618(const RangeStats* stats) { return stats->ranges[3].minimum; }
unsigned fn_8049B620(const RangeStats* stats) { return stats->ranges[3].maximum; }
unsigned fn_8049B628(const RangeStats* stats) { return stats->flags; }
unsigned fn_8049B630(const RangeStats* stats) { return (stats->flags >> 1) & 1; }
unsigned fn_8049B63C(const RangeStats* stats) { return (stats->flags >> 5) & 1; }
unsigned fn_8049B648(const RangeStats* stats) { return (stats->flags >> 3) & 1; }

void fn_8049B654(RangeStats* stats, unsigned value) {
    Range& range = stats->ranges[0];
    if (range.minimum > value)
        range.minimum = value;
    if (range.maximum < value)
        range.maximum = value;
}

void fn_8049B678(RangeStats* stats, unsigned value) {
    Range& range = stats->ranges[1];
    if (range.minimum > value)
        range.minimum = value;
    if (range.maximum < value)
        range.maximum = value;
}

void fn_8049B69C(RangeStats* stats, unsigned value) {
    Range& range = stats->ranges[2];
    if (range.minimum > value)
        range.minimum = value;
    if (range.maximum < value)
        range.maximum = value;
}

void fn_8049B6C0(RangeStats* stats, unsigned value) {
    Range& range = stats->ranges[3];
    if (range.minimum > value)
        range.minimum = value;
    if (range.maximum < value)
        range.maximum = value;
}

void fn_8049B6E4(RangeStats* stats, unsigned bits) { stats->flags |= bits; }
void fn_8049B6F4(RangeStats* stats, unsigned bits) { stats->flags &= ~bits; }
}
