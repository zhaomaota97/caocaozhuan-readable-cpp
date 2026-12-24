/* Ghidra pseudocode, not original source. Address: 10008d94 */


uint __cdecl FUN_10008d94(undefined4 param_1,undefined4 *param_2,uint param_3)

{
  uint uVar1;
  wchar_t *extraout_ECX;
  wchar_t *pwVar2;
  wchar_t *pwVar3;
  byte bVar4;
  int local_30 [11];
  
  FUN_100074a0(local_30,(undefined4 *)0x0);
  bVar4 = 0;
  pwVar2 = extraout_ECX;
  pwVar3 = extraout_ECX;
  make_c_string_character_source<>((undefined4 *)&stack0xffffffbc,param_1,param_2);
  uVar1 = FUN_10008771(local_30,pwVar2,(undefined4 *)pwVar3,param_3,bVar4);
  FUN_10007500(local_30);
  return uVar1;
}

