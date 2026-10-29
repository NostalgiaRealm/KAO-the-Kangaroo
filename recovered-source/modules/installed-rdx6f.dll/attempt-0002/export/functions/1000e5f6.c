/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000e5f6 FUN_1000e5f6
 * Signature and identifiers may be inferred. Body: 1000e5f6-1000e631
 * Decompiler message: 
 */

uint __thiscall FUN_1000e5f6(void *this,undefined4 *param_1,int *param_2,byte *param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  ushort local_10 [6];
  
  uVar1 = FUN_1000e125(this,local_10,param_2,param_3,param_4,0,0,0);
  iVar2 = FUN_1000b463(local_10,param_1);
  if (iVar2 == 1) {
    uVar1 = uVar1 | 2;
  }
  return uVar1;
}

