/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000ed82 FUN_1000ed82
 * Signature and identifiers may be inferred. Body: 1000ed82-1000edaf
 * Decompiler message: 
 */

int __cdecl FUN_1000ed82(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_1000edb0(param_1);
  if (iVar1 != 0) {
    return -1;
  }
  if ((*(byte *)((int)param_1 + 0xd) & 0x40) != 0) {
    iVar1 = FUN_1001090a(param_1[4]);
    return -(uint)(iVar1 != 0);
  }
  return 0;
}

