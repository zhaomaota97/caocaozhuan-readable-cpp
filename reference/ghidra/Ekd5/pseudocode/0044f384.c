/* Ghidra pseudocode, not original source. Address: 0044f384 */

undefined1 * __thiscall FUN_0044f384(void *this,undefined1 *param_1)

{
  byte *pbVar1;
  byte *pbVar2;
  byte bVar3;
  
  *(undefined1 *)this = *param_1;
  *(undefined1 *)((int)this + 1) = param_1[1];
  *(undefined1 *)((int)this + 2) = param_1[2];
  *(undefined1 *)((int)this + 3) = param_1[3];
  *(uint *)((int)this + 8) = (uint)(byte)param_1[4];
  *(undefined1 *)((int)this + 0xc) = param_1[5];
  *(undefined1 *)((int)this + 0xd) = param_1[6];
  *(undefined1 *)((int)this + 0xe) = param_1[7];
  *(undefined1 *)((int)this + 0xf) = param_1[8];
  *(undefined1 *)((int)this + 0x11) = param_1[9];
  *(undefined1 *)((int)this + 4) = param_1[10];
  *(undefined1 *)((int)this + 5) = param_1[0xb];
  *(uint *)((int)this + 0x500) = (uint)(byte)param_1[0xc];
  *(uint *)((int)this + 0x504) = (uint)(byte)param_1[0xd];
  pbVar1 = param_1 + 0xe;
  pbVar2 = param_1 + 0xf;
  param_1 = param_1 + 0x10;
  *(uint *)((int)this + 0x4fc) = (uint)*pbVar1 + (uint)*pbVar2 * 0x100;
  for (bVar3 = 0; bVar3 < 0xfa; bVar3 = bVar3 + 1) {
    *(undefined1 *)((int)this + (uint)bVar3 * 5 + 0x19) = *param_1;
    *(undefined1 *)((int)this + (uint)bVar3 * 5 + 0x1a) = param_1[1];
    *(undefined1 *)((int)this + (uint)bVar3 * 5 + 0x1b) = param_1[2];
    *(undefined1 *)((int)this + (uint)bVar3 * 5 + 0x1c) = param_1[3];
    *(undefined1 *)((int)this + (uint)bVar3 * 5 + 0x1d) = param_1[4];
    param_1 = param_1 + 5;
  }
  return param_1;
}

