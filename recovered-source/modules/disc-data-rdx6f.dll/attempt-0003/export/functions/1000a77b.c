/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000a77b FUN_1000a77b
 * Signature and identifiers may be inferred. Body: 1000a77b-1000a813
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000a77b(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int local_c;
  int local_8;
  
  if (DAT_100e0670 == 0) {
    FUN_1000cc6c();
  }
  GetModuleFileNameA((HMODULE)0x0,&DAT_100dec1c,0x104);
  _DAT_100dec08 = &DAT_100dec1c;
  pbVar2 = &DAT_100dec1c;
  if (*DAT_100e06c0 != 0) {
    pbVar2 = DAT_100e06c0;
  }
  FUN_1000a814(pbVar2,(undefined4 *)0x0,(byte *)0x0,&local_8,&local_c);
  puVar1 = _malloc(local_c + local_8 * 4);
  if (puVar1 == (undefined4 *)0x0) {
    __amsg_exit(8);
  }
  FUN_1000a814(pbVar2,puVar1,(byte *)(puVar1 + local_8),&local_8,&local_c);
  _DAT_100debf0 = puVar1;
  _DAT_100debec = local_8 + -1;
  return;
}

