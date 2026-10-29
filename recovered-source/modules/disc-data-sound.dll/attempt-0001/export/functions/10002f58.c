/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10002f58 FUN_10002f58
 * Signature and identifiers may be inferred. Body: 10002f58-10002ff0
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_10002f58(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int local_c;
  int local_8;
  
  if (DAT_10009548 == 0) {
    FUN_10004408();
  }
  GetModuleFileNameA((HMODULE)0x0,&DAT_10007f34,0x104);
  _DAT_10007f20 = &DAT_10007f34;
  pbVar2 = &DAT_10007f34;
  if (*DAT_10009574 != 0) {
    pbVar2 = DAT_10009574;
  }
  FUN_10002ff1(pbVar2,(undefined4 *)0x0,(byte *)0x0,&local_8,&local_c);
  puVar1 = _malloc(local_c + local_8 * 4);
  if (puVar1 == (undefined4 *)0x0) {
    __amsg_exit(8);
  }
  FUN_10002ff1(pbVar2,puVar1,(byte *)(puVar1 + local_8),&local_8,&local_c);
  _DAT_10007f08 = puVar1;
  _DAT_10007f04 = local_8 + -1;
  return;
}

