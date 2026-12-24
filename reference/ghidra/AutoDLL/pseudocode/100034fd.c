/* Ghidra pseudocode, not original source. Address: 100034fd */


/* Library Function - Single Match
    void __cdecl __scrt_uninitialize_type_info(void)
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl __scrt_uninitialize_type_info(void)

{
  ___std_type_info_destroy_list((PSLIST_HEADER)&DAT_1001f238);
  return;
}

