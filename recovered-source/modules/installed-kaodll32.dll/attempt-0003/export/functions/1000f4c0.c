/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000f4c0 __fltout
 * Signature and identifiers may be inferred. Body: 1000f4c0-1000f526
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __fltout
   
   Library: Visual Studio 1998 Release */

undefined * __fltout(void)

{
  uint local_c;
  uint local_8;
  ushort local_4;
  
  FUN_1000f530(&local_c,(uint *)&stack0x00000004);
  _DAT_100198c0 = FUN_100102c0(local_c,local_8,local_4,0x11,0,&DAT_10019898);
  _DAT_100198c4 = &DAT_1001989c;
  _DAT_100198b8 = (int)DAT_1001989a;
  _DAT_100198bc = (int)DAT_10019898;
  return &DAT_100198b8;
}

