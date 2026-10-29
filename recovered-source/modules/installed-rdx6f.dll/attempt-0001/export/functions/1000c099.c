/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c099 FUN_1000c099
 * Signature and identifiers may be inferred. Body: 1000c099-1000c0f1
 * Decompiler message: 
 */

int __cdecl FUN_1000c099(LPSTR param_1,WCHAR param_2)

{
  int iVar1;
  bool bVar2;
  
  InterlockedIncrement(&DAT_100deef0);
  bVar2 = DAT_100deee0 != 0;
  if (bVar2) {
    InterlockedDecrement(&DAT_100deef0);
    FUN_10009fed(0x13);
  }
  iVar1 = FUN_1000c0f2(param_1,param_2);
  if (bVar2) {
    FUN_1000a04e(0x13);
  }
  else {
    InterlockedDecrement(&DAT_100deef0);
  }
  return iVar1;
}

