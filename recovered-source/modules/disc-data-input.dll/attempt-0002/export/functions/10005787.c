/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005787 FUN_10005787
 * Signature and identifiers may be inferred. Body: 10005787-1000581f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10005787(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int local_c;
  int local_8;
  
  if (DAT_1000ac44 == 0) {
    FUN_10006f1d();
  }
  GetModuleFileNameA((HMODULE)0x0,&DAT_1000a650,0x104);
  _DAT_1000a5b4 = &DAT_1000a650;
  pbVar2 = &DAT_1000a650;
  if (*DAT_1000bc64 != 0) {
    pbVar2 = DAT_1000bc64;
  }
  FUN_10005820(pbVar2,(undefined4 *)0x0,(byte *)0x0,&local_8,&local_c);
  puVar1 = _malloc(local_c + local_8 * 4);
  if (puVar1 == (undefined4 *)0x0) {
    __amsg_exit(8);
  }
  FUN_10005820(pbVar2,puVar1,(byte *)(puVar1 + local_8),&local_8,&local_c);
  _DAT_1000a59c = puVar1;
  _DAT_1000a598 = local_8 + -1;
  return;
}

