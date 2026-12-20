# JPSGeneralEntity dispatch evidence

The SEME4Q REL has 54 consecutive functions in section 1 at [0x1EE208, 0x1EFD1C). The constructor at +0x1EC3F8 references section 7 +0x16BB4 and installs the secondary table at +0x16BC4 on the subobject at offset 8. The secondary entries at offsets 0x34–0x44 and 0x58–0x118 point through thunks that subtract 8 from this. The intervening four entries point into the DOL.

The component array at +0x18, count at +0x20 and rendering guard at +0x34 follow retail loads. Most property calls stop at the first accepting component. Four metadata setters return false directly. BuildVisibleSet snapshots the count, while GetPropertyNames reads it each iteration.

The P6 debug REL contains JPSGeneralEntity.cpp at file offset 5938328. The Wii U Launch.rpx symbol table entry 471160 names __vtbl__16JPSGeneralEntity at 0x1020E8F4. Section 8 relocations identify the corresponding method slots at +0xEC–0x10C and +0x114–0x294, stride 8. The float setter at EM1 slot 0xDC passes f1. The final getter and setter each carry an additional size argument. These observations support the 16 getter and 16 setter overloads. Identical register patterns cannot distinguish all individual types, so their ordering and the unused slot signatures remain provisional. The C linkage names are project aliases.

Compiled with Wii 1.3 using rebuild.compile_unit and the local use_lmw_stmw pragma. The complete object .text matches all 6,932 retail bytes directly at REL file offset 0x1EE34C. The range does not establish the original translation unit boundaries.
