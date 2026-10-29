/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 100026ee FUN_100026ee
 * Signature and identifiers may be inferred. Body: 100026ee-100027c5
 * Decompiler message: 
 */

ushort * __cdecl FUN_100026ee(ushort *param_1)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  byte local_8;
  
  iVar3 = FUN_10002687((int)param_1);
  if (iVar3 == 0) {
    uVar2 = *param_1;
    for (uVar1 = 4; uVar1 < uVar2; uVar1 = uVar1 + 1) {
      local_8 = (byte)uVar2;
      *(byte *)((uint)uVar1 + (int)param_1) = *(byte *)((uint)uVar1 + (int)param_1) ^ local_8;
    }
    for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1) {
      *(undefined *)((uint)uVar1 + (int)param_1) = (&DAT_10015c38)[uVar1];
    }
  }
  return param_1 + 2;
}

