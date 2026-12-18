/* Ghidra pseudocode, not original source. Address: 0043f7cf */

uint __thiscall FUN_0043f7cf(void *this,uint param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  byte local_c;
  
  bVar1 = FUN_0043b470(this);
  if (bVar1 < 0x1b) {
    uVar2 = FUN_00443070(&DAT_004ae4e0 + (uint)bVar1 * 0x3c,param_1 & 0xff);
    local_c = (byte)uVar2;
    iVar3 = FUN_00407a09(&DAT_004a1b68 + *(int *)this * 0x48,this,'\"');
    if ((iVar3 != 0) && ((uVar2 & 0xff) != 0xff)) {
      local_c = 1;
    }
    uVar2 = (uint)local_c;
  }
  else {
    uVar2 = 0xff;
  }
  return uVar2;
}

