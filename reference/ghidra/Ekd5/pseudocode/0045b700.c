/* Ghidra pseudocode, not original source. Address: 0045b700 */

int * __thiscall FUN_0045b700(void *this,int *param_1)

{
  bool bVar1;
  char cVar2;
  undefined3 extraout_var;
  undefined1 local_c;
  
  *(int *)this = *param_1;
  FUN_004065a0((void *)((int)this + 6),(undefined1 *)((int)param_1 + 6));
  *(char *)((int)this + 8) = (char)param_1[2];
  FUN_004065a0((void *)((int)this + 9),(undefined1 *)((int)param_1 + 9));
  *(char *)((int)this + 0xc) = (char)param_1[3];
  *(undefined1 *)((int)this + 0xd) = *(undefined1 *)((int)param_1 + 0xd);
  bVar1 = FUN_00406710((int)this);
  if (CONCAT31(extraout_var,bVar1) != 0) {
    cVar2 = FUN_00418d80((int)(&DAT_004a1b68 + *(int *)this * 0x48));
    if (cVar2 == '\0') {
      local_c = 7;
      goto LAB_0045b793;
    }
  }
  local_c = 3;
LAB_0045b793:
  *(undefined1 *)((int)this + 0xe) = local_c;
  *(undefined1 *)((int)this + 0xb) = *(undefined1 *)((int)param_1 + 0xb);
  *(undefined1 *)((int)this + 0xf) = *(undefined1 *)((int)param_1 + 0xf);
  *(int *)((int)this + 0x10) = param_1[4];
  *(int *)((int)this + 0x14) = param_1[5];
  *(char *)((int)this + 0x18) = (char)param_1[6];
  *(undefined1 *)((int)this + 0x19) = *(undefined1 *)((int)param_1 + 0x19);
  *(undefined1 *)((int)this + 0x1a) = *(undefined1 *)((int)param_1 + 0x1a);
  *(undefined1 *)((int)this + 0x1b) = *(undefined1 *)((int)param_1 + 0x1b);
  *(char *)((int)this + 0x1c) = (char)param_1[7];
  *(undefined1 *)((int)this + 0x1d) = *(undefined1 *)((int)param_1 + 0x1d);
  *(undefined1 *)((int)this + 0x1e) = *(undefined1 *)((int)param_1 + 0x1e);
  *(int *)((int)this + 0x20) = param_1[8];
  *(undefined1 *)((int)this + 5) = *(undefined1 *)((int)param_1 + 5);
  return this;
}

