/* Ghidra pseudocode, not original source. Address: 1000a518 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* Library Function - Single Match
    public: void __thiscall __crt_seh_guarded_call<void>::operator()<class
   <lambda_e5124f882df8998aaf41531e079ba474>,class <lambda_3e16ef9562a7dcce91392c22ab16ea36> &,class
   <lambda_e25ca0880e6ef98be67edffd8c599615> >(class <lambda_e5124f882df8998aaf41531e079ba474>
   &&,class <lambda_3e16ef9562a7dcce91392c22ab16ea36> &,class
   <lambda_e25ca0880e6ef98be67edffd8c599615> &&)
   
   Library: Visual Studio 2019 Release */

void __thiscall
__crt_seh_guarded_call<void>::
operator()<<lambda_e5124f882df8998aaf41531e079ba474>,<lambda_3e16ef9562a7dcce91392c22ab16ea36>&,<lambda_e25ca0880e6ef98be67edffd8c599615>_>
          (__crt_seh_guarded_call<void> *this,<lambda_e5124f882df8998aaf41531e079ba474> *param_1,
          <lambda_3e16ef9562a7dcce91392c22ab16ea36> *param_2,
          <lambda_e25ca0880e6ef98be67edffd8c599615> *param_3)

{
  undefined **ppuVar1;
  int *piVar2;
  void *local_14;
  
  ___acrt_lock(*(int *)param_1);
  for (piVar2 = &DAT_1001f430; piVar2 != &DAT_1001f434; piVar2 = piVar2 + 1) {
    if ((undefined **)*piVar2 != &PTR_DAT_1001e0d8) {
      ppuVar1 = __updatetlocinfoEx_nolock(piVar2,&PTR_DAT_1001e0d8);
      *piVar2 = (int)ppuVar1;
    }
  }
  FUN_1000a57a();
  ExceptionList = local_14;
  return;
}

