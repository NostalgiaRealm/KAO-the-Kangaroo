/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000a7eb FUN_1000a7eb
 * Signature and identifiers may be inferred. Body: 1000a7eb-1000a883
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000a7eb(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int local_c;
  int local_8;
  
  if (DAT_100e0650 == 0) {
    FUN_1000ccdc();
  }
  GetModuleFileNameA((HMODULE)0x0,&DAT_100dec14,0x104);
  _DAT_100dec00 = &DAT_100dec14;
  pbVar2 = &DAT_100dec14;
  if (*DAT_100e06a0 != 0) {
    pbVar2 = DAT_100e06a0;
  }
  FUN_1000a884(pbVar2,(undefined4 *)0x0,(byte *)0x0,&local_8,&local_c);
  puVar1 = _malloc(local_c + local_8 * 4);
  if (puVar1 == (undefined4 *)0x0) {
    __amsg_exit(8);
  }
  FUN_1000a884(pbVar2,puVar1,(byte *)(puVar1 + local_8),&local_8,&local_c);
  _DAT_100debe8 = puVar1;
  _DAT_100debe4 = local_8 + -1;
  return;
}

