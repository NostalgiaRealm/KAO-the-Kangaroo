/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000bb50 FUN_1000bb50
 * Signature and identifiers may be inferred. Body: 1000bb50-1000bb6e
 * Decompiler message: 
 */

int __cdecl FUN_1000bb50(byte *param_1,byte *param_2,int param_3)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  
  bVar2 = false;
  iVar1 = 0;
  bVar3 = true;
  if (param_3 != 0) {
    do {
      if (param_3 == 0) break;
      param_3 = param_3 + -1;
      bVar2 = *param_1 < *param_2;
      bVar3 = *param_1 == *param_2;
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    } while (bVar3);
    if (!bVar3) {
      iVar1 = (1 - (uint)bVar2) - (uint)(bVar2 != 0);
    }
  }
  return iVar1;
}

