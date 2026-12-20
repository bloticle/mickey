# MouseTrap archive

[Archive.cpp](../Code/Engine/Archive.cpp) covers SEME4Q REL 1 text offsets 0x25DF74 through 0x25E283. The engine directory is provisional. The reference builds support the filename and class name. Neither establishes the original EM1 directory. The C linkage names let the build retain its existing linker symbols while the C++ ABI is under investigation.

## Retail evidence

- At 0x25DC88 initialization rejects an already open archive and buffers shorter than 0x320 bytes. It stores the buffer at +0 and +4, sets the offset at +8 to 0x320 and the byte capacity at +0xC to the supplied size.
- At 0x25DE28 opening for load sets +0x10 to one, then checks version 16 and the GAME magic. The single-chunk path at 0x25DEA0 clears the header while retaining the buffer. This explains why IsOpen tests the buffer.
- At 0x25E150 GetSize returns zero when closed, the supplied buffer length when loading and the current offset when saving. At 0x25E284 the writer rejects closed archives, loading mode and a missing active chunk at +0x14.
- At 0x25E030 the loop retains bit zero of each of 128 bytes beginning at header offset 0x158. The copy sequence at 0x2602F8 confirms that length. The remaining header regions retain offset names until their contents can be identified.
- The last five wrappers supply four-byte words, floats, terminated strings, 12-byte values and 36-byte values. The point and matrix types are provisional. The key's meaning and the original overload signatures remain open.

## Reference evidence

In the early EM2 Wii Mickey240490.240491.rel, the 36-byte wrapper at file offset 0x44607C matches the EM1 wrapper at text offset 0x25E278. Nearby relocations at file offsets 0x44601E and 0x4461CE point to Archive.cpp. The same string pool mentions single-chunk mode and fixed strings.

The Wii U Launch.rpx symbol table includes IsOpen, IsLoading, IsSaving, GetHeader and GetSize methods on MouseTrap::Archive. Its Serialize overloads mention NiFixedString, NiPoint3 and NiMatrix3. The EM1 implementation uses its own observed calling convention.
