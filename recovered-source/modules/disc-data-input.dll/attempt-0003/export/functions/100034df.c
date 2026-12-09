/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 100034df FUN_100034df
 * Signature and identifiers may be inferred. Body: 100034df-1000350c
 * Decompiler message: 
 */

int __cdecl FUN_100034df(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_1000350d(param_1);
  if (iVar1 != 0) {
    return -1;
  }
  if ((*(byte *)((int)param_1 + 0xd) & 0x40) != 0) {
    iVar1 = FUN_10005c98(param_1[4]);
    return -(uint)(iVar1 != 0);
  }
  return 0;
}

