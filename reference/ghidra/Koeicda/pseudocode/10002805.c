/* Ghidra pseudocode, not original source. Address: 10002805 */


/* Library Function - Single Match
    __onexit_lk
   
   Library: Visual Studio 2003 Release */

void __onexit_lk(void)

{
  size_t sVar1;
  void *pvVar2;
  size_t sVar3;
  undefined4 unaff_EDI;
  
  sVar1 = __msize(DAT_10009128);
  if (sVar1 < (uint)((int)DAT_10009124 + (4 - (int)DAT_10009128))) {
    sVar3 = 0x800;
    if (sVar1 < 0x800) {
      sVar3 = sVar1;
    }
    pvVar2 = _realloc(DAT_10009128,sVar3 + sVar1);
    if (pvVar2 == (void *)0x0) {
      pvVar2 = _realloc(DAT_10009128,sVar1 + 0x10);
      if (pvVar2 == (void *)0x0) {
        return;
      }
    }
    DAT_10009124 = (undefined4 *)((int)pvVar2 + ((int)DAT_10009124 - (int)DAT_10009128 >> 2) * 4);
    DAT_10009128 = pvVar2;
  }
  *DAT_10009124 = unaff_EDI;
  DAT_10009124 = DAT_10009124 + 1;
  return;
}

