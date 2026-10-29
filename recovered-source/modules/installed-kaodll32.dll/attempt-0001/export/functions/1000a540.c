/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000a540 FUN_1000a540
 * Signature and identifiers may be inferred. Body: 1000a540-1000a640
 * Decompiler message: 
 */

ushort __cdecl FUN_1000a540(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = 0;
  uVar3 = 0;
  while ((uVar1 < 6 &&
         ((uint)*(ushort *)(&DAT_1001659d + (uint)uVar1 * 2 + param_1 * 0x24) +
          (uint)*(ushort *)(&DAT_10016591 + (uint)uVar1 * 2 + param_1 * 0x24) != 0))) {
    uVar2 = *(ushort *)(&DAT_10016591 + (uint)uVar1 * 2 + param_1 * 0x24);
    FUN_1000a641((uint)uVar2,*(short *)(&DAT_1001659d + (uint)uVar1 * 2 + param_1 * 0x24));
    uVar2 = FUN_1000a37a((uint)uVar2);
    uVar3 = uVar2 ^ uVar3;
    uVar1 = uVar1 + 1;
  }
  return uVar3;
}

