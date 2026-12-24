/* Ghidra pseudocode, not original source. Address: 10014f70 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl
FUN_10014f70(int param_1,int param_2,int param_3,uint param_4,undefined8 *param_5)

{
  uint uVar1;
  int iVar2;
  float10 fVar3;
  double dVar4;
  double dVar5;
  
  dVar4 = (double)CONCAT44(param_2 & _UNK_1001c0b4,param_1 & _DAT_1001c0b0);
  if (param_3 == 0) {
    dVar5 = DAT_1001b498;
    if (param_4 == 0x7ff00000) {
      if (dVar4 <= DAT_1001b498) {
        if (dVar4 < DAT_1001b498) {
          *param_5 = 0;
          return 0;
        }
        goto LAB_10015144;
      }
      goto LAB_10014fa7;
    }
    if (param_4 == 0xfff00000) {
      if (DAT_1001b498 < dVar4) {
        *param_5 = 0;
        return 0;
      }
      if (dVar4 < DAT_1001b498) {
        *param_5 = DAT_1001c090;
        return 0;
      }
      goto LAB_10015144;
    }
  }
  if (param_1 != 0) {
    return 0;
  }
  if (param_2 == 0x7ff00000) {
    if (0.0 < (double)CONCAT44(param_4,param_3)) {
LAB_10014fa7:
      *param_5 = DAT_1001c090;
      return 0;
    }
    dVar4 = 0.0;
    if (0.0 <= (double)CONCAT44(param_4,param_3)) {
      *param_5 = DAT_1001b498;
      return 0;
    }
    goto LAB_10015159;
  }
  if (param_2 != -0x100000) {
    return 0;
  }
  uVar1 = FUN_100152b0(param_3,param_4);
  if ((uVar1 & 0x90) == 0) {
    fVar3 = FUN_100144b0((double)CONCAT44(param_4,param_3));
    if ((double)fVar3 != (double)CONCAT44(param_4,param_3)) goto LAB_100150fd;
    dVar4 = (double)CONCAT44(param_4,param_3) * _DAT_1001c0a8;
    fVar3 = FUN_100144b0(dVar4);
    if ((double)fVar3 == dVar4) {
      iVar2 = 2;
    }
    else {
      iVar2 = 1;
    }
  }
  else {
LAB_100150fd:
    iVar2 = 0;
  }
  dVar5 = 0.0;
  if ((double)CONCAT44(param_4,param_3) <= 0.0) {
    dVar4 = DAT_1001b498;
    if ((double)CONCAT44(param_4,param_3) < 0.0) {
      if (iVar2 == 1) {
        dVar5 = DAT_1001c0a0;
      }
LAB_10015144:
      *param_5 = dVar5;
      return 0;
    }
  }
  else {
    dVar4 = DAT_1001c090;
    if (iVar2 == 1) {
      *param_5 = CONCAT44((uint)((ulonglong)DAT_1001c090 >> 0x20) ^ _UNK_1001c084,
                          SUB84(DAT_1001c090,0) ^ _DAT_1001c080);
      return 0;
    }
  }
LAB_10015159:
  *param_5 = dVar4;
  return 0;
}

