// Retail EM1 REL .text [0x290854,0x29086c); provisional accessor names.
// Provenance: auto_00_0025E150_text.s; offsets observed directly in retail.
struct ProvisionalRecord { unsigned first; unsigned second; unsigned payload; };
extern "C" unsigned* fn_1_290854(ProvisionalRecord* p) { return &p->payload; }
extern "C" unsigned fn_1_29085C(const ProvisionalRecord* p) { return p->first; }
extern "C" unsigned fn_1_290864(const ProvisionalRecord* p) { return p->second; }
