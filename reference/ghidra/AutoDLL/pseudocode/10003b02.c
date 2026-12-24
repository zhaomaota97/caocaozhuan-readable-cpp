/* Ghidra pseudocode, not original source. Address: 10003b02 */


/* WARNING: Removing unreachable block (ram,0x10003b34) */
/* WARNING: Removing unreachable block (ram,0x10003c42) */
/* WARNING: Removing unreachable block (ram,0x10003c17) */
/* WARNING: Removing unreachable block (ram,0x10003bdb) */
/* WARNING: Removing unreachable block (ram,0x10003b6f) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_10003b02(void)

{
  int *piVar1;
  uint *puVar2;
  int *piVar3;
  int iVar4;
  undefined8 uVar5;
  uint uVar6;
  BOOL BVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint in_XCR0;
  uint local_1c;
  uint local_18;
  uint local_14;
  
  DAT_1001e098 = DAT_1001e098 | 1;
  DAT_1001f274 = 0;
  BVar7 = IsProcessorFeaturePresent(10);
  uVar8 = DAT_1001e090;
  uVar6 = DAT_1001e098;
  if (BVar7 != 0) {
    piVar1 = (int *)cpuid_basic_info(0);
    puVar2 = (uint *)cpuid_Version_info(1);
    if (((piVar1[2] == 0x49656e69 && piVar1[3] == 0x6c65746e) && piVar1[1] == 0x756e6547) &&
       (((((uVar8 = *puVar2 & 0xfff3ff0, uVar8 == 0x106c0 || (uVar8 == 0x20660)) ||
          (uVar8 == 0x20670)) || ((uVar8 == 0x30650 || (uVar8 == 0x30660)))) || (uVar8 == 0x30670)))
       ) {
      _DAT_1001f278 = _DAT_1001f278 | 1;
    }
    uVar9 = 0;
    uVar10 = 0;
    local_18 = 0;
    local_1c = 0;
    if (6 < *piVar1) {
      piVar3 = (int *)cpuid_Extended_Feature_Enumeration_info(7);
      uVar9 = piVar3[1];
      local_18 = piVar3[2];
      if ((uVar9 & 0x200) != 0) {
        _DAT_1001f278 = _DAT_1001f278 | 2;
      }
      if (0 < *piVar3) {
        iVar4 = cpuid_Extended_Feature_Enumeration_info(7);
        local_1c = *(uint *)(iVar4 + 8);
      }
      if (0x23 < *piVar1) {
        iVar4 = cpuid(0x24);
        uVar10 = *(uint *)(iVar4 + 4);
      }
    }
    DAT_1001f274 = 1;
    uVar8 = DAT_1001e090 & 0xfffffffe;
    uVar6 = DAT_1001e098 | 2;
    if ((puVar2[3] & 0x100000) != 0) {
      DAT_1001f274 = 2;
      uVar8 = DAT_1001e090 & 0xffffffee;
      uVar6 = DAT_1001e098 | 6;
      if ((puVar2[3] & 0x18000000) == 0x18000000) {
        uVar5 = xinuse(0);
        local_14 = in_XCR0 & (uint)uVar5;
        if ((local_14 & 6) == 6) {
          DAT_1001f274 = 3;
          uVar6 = DAT_1001e098 | 0xe;
          if ((uVar9 & 0x20) != 0) {
            DAT_1001f274 = 5;
            uVar8 = DAT_1001e090 & 0xffffffec;
            uVar6 = DAT_1001e098 | 0x2e;
            if (((uVar9 & 0xd0030000) == 0xd0030000) && ((local_14 & 0xe0) == 0xe0)) {
              DAT_1001e098 = DAT_1001e098 | 0x6e;
              DAT_1001f274 = 6;
              uVar8 = DAT_1001e090 & 0xffffffc8;
              uVar6 = DAT_1001e098;
            }
          }
          DAT_1001e098 = uVar6;
          DAT_1001e090 = uVar8;
          if ((local_18 & 0x800000) != 0) {
            DAT_1001e090 = DAT_1001e090 & 0xfeffffff;
          }
          uVar8 = DAT_1001e090;
          uVar6 = DAT_1001e098;
          if (((local_1c & 0x80000) != 0) && ((local_14 & 0xe0) == 0xe0)) {
            _DAT_1001f270 = uVar10 & 0x400ff;
            uVar8 = ~(uVar10 >> 0x10 & 6 | 0x1000029) & DAT_1001e090;
            if (1 < (byte)_DAT_1001f270) {
              uVar8 = uVar8 & 0xffffffbf;
            }
          }
        }
      }
    }
  }
  DAT_1001e098 = uVar6;
  DAT_1001e090 = uVar8;
  return 0;
}

