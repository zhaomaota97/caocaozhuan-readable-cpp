/* Ghidra pseudocode, not original source. Address: 10003429 */


/* Library Function - Single Match
    void * __cdecl operator new(unsigned int)
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void * __cdecl operator_new(uint param_1)

{
  code *pcVar1;
  bool bVar2;
  undefined3 extraout_var;
  void *pvVar3;
  void *extraout_EAX;
  int aiStack_10 [2];
  
  do {
    aiStack_10[1] = 0x10003443;
    pvVar3 = (void *)FUN_10008fd0(param_1);
    if (pvVar3 != (void *)0x0) {
      return pvVar3;
    }
    bVar2 = FUN_10008e50(param_1);
  } while (CONCAT31(extraout_var,bVar2) != 0);
  if (param_1 != 0xffffffff) {
    __scrt_throw_std_bad_alloc();
    return extraout_EAX;
  }
  FUN_10003a2c(aiStack_10);
  FUN_100047f6(aiStack_10,&DAT_1001c840);
  pcVar1 = (code *)swi(3);
  pvVar3 = (void *)(*pcVar1)();
  return pvVar3;
}

