/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1001088d FUN_1001088d
 * Signature and identifiers may be inferred. Body: 1001088d-100108bd
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1001088d(int *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xffffffff;
  if ((*(byte *)(param_1 + 3) & 0x40) == 0) {
    FUN_1000bff5((uint)param_1);
    uVar1 = FUN_100108be(param_1);
    FUN_1000c047((uint)param_1);
  }
  else {
    param_1[3] = 0;
  }
  return uVar1;
}

