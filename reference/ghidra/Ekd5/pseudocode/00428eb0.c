/* Ghidra pseudocode, not original source. Address: 00428eb0 */

uint __cdecl
FUN_00428eb0(ushort param_1,ushort param_2,ushort param_3,undefined2 param_4,undefined2 param_5,
            undefined2 param_6,undefined2 param_7,undefined2 param_8,undefined2 param_9)

{
  byte bVar1;
  bool bVar2;
  ushort uVar3;
  undefined2 uVar4;
  uint uVar5;
  ushort *puVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined3 extraout_var;
  int iVar9;
  undefined2 extraout_var_00;
  
  uVar3 = FUN_0042896a(param_1);
  if (uVar3 < 0x80) {
    uVar5 = 0x80;
  }
  else {
    param_4 = 0;
    puVar6 = (ushort *)FUN_004268cc(CONCAT22(extraout_var_00,param_1));
    uVar3 = FUN_0042a930(puVar6);
    if (uVar3 == 0x1000) {
      bVar1 = FUN_0042a950((int)puVar6);
      uVar3 = (ushort)bVar1;
      uVar4 = FUN_0042a910(puVar6);
      puVar7 = FUN_00426db2(uVar4,uVar3);
      puVar8 = FUN_00426aa8(0x80);
      if (puVar7 == puVar8) {
        uVar5 = 0x80;
      }
      else {
        uVar5 = FUN_0042830a(&param_2,&param_3,3,3,4);
        if ((uVar5 & 0xffff) == 0xffff) {
          uVar3 = FUN_004268bc(param_1);
          bVar2 = FUN_00426886((uint)uVar3);
          if (CONCAT31(extraout_var,bVar2) == 0) {
            FUN_00428dab(&param_2,&param_3,1);
          }
          else {
            iVar9 = FUN_00429017(&param_2,&param_3);
            if (iVar9 == 0) {
              FUN_00428dab(&param_2,&param_3,1);
            }
          }
        }
        uVar5 = FUN_00428c1e(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9
                             ,puVar7);
      }
    }
    else {
      uVar5 = 0xffffffff;
    }
  }
  return uVar5;
}

