/* Ghidra pseudocode, not original source. Address: 00484c60 */

undefined4 __cdecl FUN_00484c60(int param_1)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  code *pcVar5;
  int iVar6;
  undefined4 *puVar7;
  
  iVar2 = param_1;
  switch(param_1) {
  case 2:
    puVar7 = &DAT_004bd030;
    pcVar5 = DAT_004bd030;
    break;
  default:
    return 0xffffffff;
  case 4:
  case 8:
  case 0xb:
    puVar3 = FUN_00484de0(param_1);
    puVar7 = (undefined4 *)(puVar3 + 8);
    pcVar5 = (code *)*puVar7;
    break;
  case 0xf:
    puVar7 = &DAT_004bd03c;
    pcVar5 = DAT_004bd03c;
    break;
  case 0x15:
    puVar7 = &DAT_004bd034;
    pcVar5 = DAT_004bd034;
    break;
  case 0x16:
    puVar7 = &DAT_004bd038;
    pcVar5 = DAT_004bd038;
  }
  iVar1 = DAT_004bccd4;
  iVar4 = DAT_0048f3cc;
  if (pcVar5 == (code *)0x1) {
    return 0;
  }
  if (pcVar5 == (code *)0x0) {
                    /* WARNING: Subroutine does not return */
    __exit(3);
  }
  if (((param_1 == 8) || (param_1 == 0xb)) || (iVar6 = param_1, param_1 == 4)) {
    DAT_004bccd4 = 0;
    iVar6 = iVar1;
    if (param_1 == 8) {
      DAT_0048f3cc = 0x8c;
      param_1 = iVar4;
      goto LAB_00484d1f;
    }
  }
  else {
LAB_00484d1f:
    if (iVar2 == 8) {
      if (DAT_0048f3c0 < DAT_0048f3c4 + DAT_0048f3c0) {
        iVar4 = (DAT_0048f3c4 + DAT_0048f3c0) - DAT_0048f3c0;
        puVar7 = (undefined4 *)(DAT_0048f3c0 * 0xc + 0x48f350);
        do {
          *puVar7 = 0;
          puVar7 = puVar7 + 3;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      goto LAB_00484d56;
    }
  }
  *puVar7 = 0;
LAB_00484d56:
  if (iVar2 == 8) {
    (*pcVar5)(8,DAT_0048f3cc);
  }
  else {
    (*pcVar5)(iVar2);
    if ((iVar2 != 0xb) && (iVar2 != 4)) {
      return 0;
    }
  }
  if (iVar2 == 8) {
    DAT_0048f3cc = param_1;
  }
  DAT_004bccd4 = iVar6;
  return 0;
}

