/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000eec1 FUN_1000eec1
 * Signature and identifiers may be inferred. Body: 1000eec1-1000ef2f
 * Decompiler message: 
 */

uint __cdecl FUN_1000eec1(uint param_1)

{
  void *extraout_ECX;
  bool bVar1;
  void *this;
  
  if (DAT_100ded60 == 0) {
    if ((0x60 < (int)param_1) && ((int)param_1 < 0x7b)) {
      return param_1 - 0x20;
    }
  }
  else {
    InterlockedIncrement(&DAT_100deef0);
    bVar1 = DAT_100deee0 != 0;
    this = extraout_ECX;
    if (bVar1) {
      InterlockedDecrement(&DAT_100deef0);
      this = (void *)0x13;
      FUN_10009fed(0x13);
    }
    param_1 = FUN_1000ef30(this,param_1);
    if (bVar1) {
      FUN_1000a04e(0x13);
    }
    else {
      InterlockedDecrement(&DAT_100deef0);
    }
  }
  return param_1;
}

