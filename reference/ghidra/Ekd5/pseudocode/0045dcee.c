/* Ghidra pseudocode, not original source. Address: 0045dcee */

int __cdecl FUN_0045dcee(uint param_1,uint param_2,int param_3)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  
  puVar1 = *(undefined2 **)(param_3 + (param_2 & 0xff) * 4);
  uVar2 = FUN_0042a910(*(undefined2 **)(param_3 + (param_1 & 0xff) * 4));
  uVar3 = FUN_0042a910(puVar1);
  return CONCAT22(extraout_var,uVar2) - CONCAT22(extraout_var_00,uVar3);
}

