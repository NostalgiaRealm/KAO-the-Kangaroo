/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100032dd FUN_100032dd
 * Signature and identifiers may be inferred. Body: 100032dd-10003315
 * Decompiler message: 
 */

void FUN_100032dd(void)

{
  if ((DAT_10007e80 == 1) || ((DAT_10007e80 == 0 && (DAT_10007e84 == 1)))) {
    FUN_10003316(0xfc);
    if (DAT_1000803c != (code *)0x0) {
      (*DAT_1000803c)();
    }
    FUN_10003316(0xff);
  }
  return;
}

