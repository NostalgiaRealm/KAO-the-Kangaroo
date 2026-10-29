/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10002b57 FUN_10002b57
 * Signature and identifiers may be inferred. Body: 10002b57-10002b74
 * Decompiler message: 
 */

void FUN_10002b57(void)

{
  FUN_100020ba();
  if (DAT_10007158 != 0xffffffff) {
    TlsFree(DAT_10007158);
    DAT_10007158 = 0xffffffff;
  }
  return;
}

