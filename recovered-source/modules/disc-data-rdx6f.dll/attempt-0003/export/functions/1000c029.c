/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000c029 FUN_1000c029
 * Signature and identifiers may be inferred. Body: 1000c029-1000c081
 * Decompiler message: 
 */

int __cdecl FUN_1000c029(LPSTR param_1,WCHAR param_2)

{
  int iVar1;
  bool bVar2;
  
  InterlockedIncrement(&DAT_100deef8);
  bVar2 = DAT_100deee8 != 0;
  if (bVar2) {
    InterlockedDecrement(&DAT_100deef8);
    FUN_10009f7d(0x13);
  }
  iVar1 = FUN_1000c082(param_1,param_2);
  if (bVar2) {
    FUN_10009fde(0x13);
  }
  else {
    InterlockedDecrement(&DAT_100deef8);
  }
  return iVar1;
}

