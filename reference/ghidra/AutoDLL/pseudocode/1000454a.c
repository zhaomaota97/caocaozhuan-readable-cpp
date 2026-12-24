/* Ghidra pseudocode, not original source. Address: 1000454a */


/* Library Function - Single Match
    ___std_type_info_destroy_list
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl ___std_type_info_destroy_list(PSLIST_HEADER param_1)

{
  _SINGLE_LIST_ENTRY *p_Var1;
  PSINGLE_LIST_ENTRY p_Var2;
  
  p_Var2 = InterlockedFlushSList(param_1);
  while (p_Var2 != (PSINGLE_LIST_ENTRY)0x0) {
    p_Var1 = p_Var2->Next;
    thunk_FUN_1000a970(p_Var2);
    p_Var2 = p_Var1;
  }
  return;
}

