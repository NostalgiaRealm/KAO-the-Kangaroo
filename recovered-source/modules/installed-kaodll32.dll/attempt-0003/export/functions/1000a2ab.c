/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000a2ab FUN_1000a2ab
 * Signature and identifiers may be inferred. Body: 1000a2ab-1000a379
 * Decompiler message: 
 */

short __cdecl FUN_1000a2ab(int param_1,uint param_2,short *param_3)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  uVar2 = 0;
  uVar1 = 0;
  sVar3 = 0;
  if (*param_3 == 0) {
    uVar2 = 4;
    uVar1 = 1;
  }
  while (uVar2 < param_2) {
    if (uVar2 < (ushort)param_3[uVar1]) {
      sVar3 = (ushort)*(byte *)((uint)uVar2 + param_1) + sVar3;
      uVar2 = uVar2 + 1;
    }
    else {
      uVar2 = param_3[uVar1] + 4;
      uVar1 = uVar1 + 1;
    }
  }
  return sVar3;
}

