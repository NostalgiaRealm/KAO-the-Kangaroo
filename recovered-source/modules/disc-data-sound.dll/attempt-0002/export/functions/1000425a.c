/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 1000425a FUN_1000425a
 * Signature and identifiers may be inferred. Body: 1000425a-10004282
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1000425a(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_10008300;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_100081d0 = 0;
  _DAT_100081ec = 0;
  DAT_10008404 = 0;
  DAT_100081e0 = 0;
  DAT_100081e4 = 0;
  DAT_100081e8 = 0;
  return;
}

