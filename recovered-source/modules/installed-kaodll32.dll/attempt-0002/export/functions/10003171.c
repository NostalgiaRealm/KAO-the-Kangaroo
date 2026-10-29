/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10003171 FUN_10003171
 * Signature and identifiers may be inferred. Body: 10003171-100031d3
 * Decompiler message: 
 */

ushort __cdecl FUN_10003171(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  for (uVar1 = 0; uVar1 < 0x400; uVar1 = uVar1 + 1) {
    uVar2 = *(ushort *)(param_1 + (uint)uVar1 * 2) ^ uVar2;
  }
  return uVar2;
}

