/* Ghidra pseudocode, not original source. Address: 00443d8d */

void __thiscall FUN_00443d8d(void *this,int param_1,int param_2)

{
  byte *_Dst;
  
  _Dst = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  _memset(_Dst,0,0x4000);
  FUN_0041e5db();
  FUN_00443aed(this,param_2,1);
  FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,_Dst,param_1
              );
  FUN_0041e5f6();
  return;
}

