/* Ghidra pseudocode, not original source. Address: 00480ef0 */

/* Library Function - Single Match
    __global_unwind2
   
   Library: Visual Studio */

void __cdecl __global_unwind2(PVOID param_1)

{
  RtlUnwind(param_1,(PVOID)0x480f08,(PEXCEPTION_RECORD)0x0,(PVOID)0x0);
  return;
}

