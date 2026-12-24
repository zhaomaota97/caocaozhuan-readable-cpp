/* Ghidra pseudocode, not original source. Address: 10013bde */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 __cdecl FUN_10013bde(double param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  double dVar6;
  double dVar7;
  undefined1 in_XMM0 [16];
  double dVar8;
  double dVar9;
  double dVar10;
  double local_c;
  
  iVar4 = 0;
  while( true ) {
    uVar2 = (uint)(ushort)(in_XMM0._6_2_ >> 4);
    dVar6 = (double)(in_XMM0._0_8_ & (ulonglong)_DAT_1001bd00 | (ulonglong)DAT_1001bd70);
    dVar7 = (double)(in_XMM0._0_8_ & _UNK_1001bd08 | _UNK_1001bd78);
    uVar1 = SUB82(_DAT_1001bd20 + dVar6,0) & 0x7f0;
    dVar10 = (double)(_UNK_1001bd38 & (ulonglong)dVar7);
    dVar9 = (double)(_DAT_1001bd30 & (ulonglong)dVar6) * *(double *)(&DAT_1001b8c0 + uVar1) -
            _DAT_1001bd10;
    dVar6 = (dVar6 - (double)(_DAT_1001bd30 & (ulonglong)dVar6)) *
            *(double *)(&DAT_1001b8c0 + uVar1);
    dVar8 = (dVar7 - dVar10) * *(double *)(&UNK_1001b8c8 + uVar1);
    dVar7 = dVar6 + dVar9;
    in_XMM0._8_8_ = dVar8 + (dVar10 * *(double *)(&UNK_1001b8c8 + uVar1) - _UNK_1001bd18);
    uVar3 = uVar2 - 1;
    if (uVar3 < 0x7fe) {
      iVar4 = (uVar2 - 0x3ff) + iVar4;
      dVar10 = (double)iVar4;
      iVar5 = 0;
      if (uVar1 + iVar4 * 0x400 == 0) {
        iVar5 = 0x10;
      }
      return (float10)(((_UNK_1001bdc8 * in_XMM0._8_8_ + _UNK_1001bdd8) * in_XMM0._8_8_ +
                       _UNK_1001bde8) * in_XMM0._8_8_ * in_XMM0._8_8_ +
                       ((_DAT_1001bdc0 * dVar7 + _DAT_1001bdd0) * dVar7 + _DAT_1001bde0) *
                       dVar7 * dVar7 * dVar7 * dVar7 * dVar7 + _DAT_1001bdf0 * dVar7 +
                       *(double *)(&UNK_1001b4b8 + uVar1) + dVar10 * _UNK_1001bd48 +
                       (double)((ulonglong)dVar8 & *(ulonglong *)(&UNK_1001bd58 + iVar5)) +
                      *(double *)(&DAT_1001b4b0 + uVar1) + dVar9 + dVar10 * _DAT_1001bd40 +
                      (double)((ulonglong)dVar6 & *(ulonglong *)(&DAT_1001bd50 + iVar5)));
    }
    local_c = (double)-(ulonglong)(_DAT_1001bd80 == param_1);
    if (SUB82(local_c,0) != 0) break;
    if (uVar3 != 0xffffffff) {
      if (uVar3 < 0x7ff) {
        if (DAT_1001bd70 ==
            (double)((ulonglong)param_1 & (ulonglong)_DAT_1001bd00 | (ulonglong)DAT_1001bd70)) {
          return (float10)_DAT_1001bda8;
        }
        iVar4 = 0x3e9;
        local_c = _DAT_1001bd00;
      }
      else if (((uVar2 & 0x7ff) < 0x7ff) ||
              (SUB84(param_1,0) == 0 && ((ulonglong)param_1 & 0xfffff00000000) == 0)) {
        local_c = -NAN;
        iVar4 = 9;
      }
      else {
        iVar4 = 0x3e9;
      }
      goto LAB_10013dea;
    }
    in_XMM0._0_8_ = param_1 * DAT_1001bd90;
    iVar4 = -0x34;
  }
  iVar4 = 8;
  local_c = DAT_1001bda0;
LAB_10013dea:
  FUN_10013230(&param_1,&param_1,&local_c,iVar4);
  return (float10)local_c;
}

