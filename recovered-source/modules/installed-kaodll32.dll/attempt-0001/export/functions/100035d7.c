/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 100035d7 FUN_100035d7
 * Signature and identifiers may be inferred. Body: 100035d7-10003638
 * Decompiler message: 
 */

undefined4 FUN_100035d7(void)

{
  int iVar1;
  ushort *_Format;
  
  if ((DAT_1001592c == 0) || (iVar1 = FUN_10006231(), iVar1 == 0)) {
    FUN_10002d9e();
    FUN_10002918();
    _Format = FUN_100026ee((ushort *)&DAT_10015cc0);
    _sprintf(&DAT_10017e38,(char *)_Format);
    FUN_10003483((uint *)&DAT_10017e38);
  }
  return 0;
}

