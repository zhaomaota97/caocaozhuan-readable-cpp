/* Ghidra pseudocode, not original source. Address: 0047ec2b */

void __cdecl FUN_0047ec2b(int *param_1,int *param_2)

{
  BOOL BVar1;
  int iVar2;
  int iVar3;
  undefined1 local_14 [8];
  int local_c;
  int local_8;
  
  BVar1 = SystemParametersInfoA(0x30,0,local_14,0);
  if (BVar1 == 0) {
    iVar2 = GetSystemMetrics(0);
    *param_1 = iVar2;
    local_8 = GetSystemMetrics(1);
  }
  else {
    *param_1 = local_c;
  }
  *param_2 = local_8;
  iVar2 = GetSystemMetrics(0xf);
  iVar3 = GetSystemMetrics(4);
  *param_2 = *param_2 - (iVar2 + iVar3);
  return;
}

