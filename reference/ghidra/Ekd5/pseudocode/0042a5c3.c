/* Ghidra pseudocode, not original source. Address: 0042a5c3 */

undefined2 * __thiscall FUN_0042a5c3(void *this,undefined2 *param_1)

{
  *(undefined2 *)this = *param_1;
  *(undefined2 *)((int)this + 2) = param_1[1];
  *(undefined2 *)((int)this + 4) = param_1[2];
  *(undefined2 *)((int)this + 6) = param_1[3];
  *(undefined2 *)((int)this + 8) = param_1[4];
  *(undefined2 *)((int)this + 10) = param_1[5];
  *(undefined2 *)((int)this + 0xc) = param_1[6];
  *(undefined2 *)((int)this + 0xe) = param_1[7];
  *(undefined2 *)((int)this + 0x16) = param_1[8];
  *(undefined2 *)((int)this + 0x18) = param_1[9];
  *(undefined2 *)((int)this + 0x1a) = param_1[10];
  *(undefined2 *)((int)this + 0x1c) = param_1[0xb];
  *(undefined2 *)((int)this + 0x28) = param_1[0xc];
  *(undefined2 *)((int)this + 0x2c) = param_1[0xd];
  *(undefined2 *)((int)this + 0x2e) = param_1[0xe];
  *(undefined2 *)((int)this + 0x30) = param_1[0xf];
  *(undefined2 *)((int)this + 0x38) = param_1[0x10];
  *(undefined2 *)((int)this + 0x3a) = param_1[0x11];
  return param_1 + 0x12;
}

