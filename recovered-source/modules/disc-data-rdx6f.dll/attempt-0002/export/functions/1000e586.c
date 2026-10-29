/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000e586 FUN_1000e586
 * Signature and identifiers may be inferred. Body: 1000e586-1000e5c1
 * Decompiler message: 
 */

uint __thiscall FUN_1000e586(void *this,undefined4 *param_1,int *param_2,byte *param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  ushort local_10 [6];
  
  uVar1 = FUN_1000e0b5(this,local_10,param_2,param_3,param_4,0,0,0);
  iVar2 = FUN_1000b3f3(local_10,param_1);
  if (iVar2 == 1) {
    uVar1 = uVar1 | 2;
  }
  return uVar1;
}

