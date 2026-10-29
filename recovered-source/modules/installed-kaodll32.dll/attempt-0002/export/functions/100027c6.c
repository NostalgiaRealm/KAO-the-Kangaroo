/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 100027c6 FUN_100027c6
 * Signature and identifiers may be inferred. Body: 100027c6-10002885
 * Decompiler message: 
 */

uint * __cdecl FUN_100027c6(uint *param_1)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  char *pcVar4;
  byte local_8;
  
  iVar3 = FUN_10002687((int)param_1);
  if ((iVar3 != 0) && (pcVar4 = FUN_1000ac90(param_1), pcVar4 != (char *)0x4)) {
    pcVar4 = FUN_1000ac90(param_1);
    uVar2 = (short)pcVar4 - 4;
    *(ushort *)param_1 = uVar2;
    for (uVar1 = 4; uVar1 < uVar2; uVar1 = uVar1 + 1) {
      local_8 = (byte)uVar2;
      *(byte *)((uint)uVar1 + (int)param_1) = *(byte *)((uint)uVar1 + (int)param_1) ^ local_8;
    }
  }
  return param_1;
}

