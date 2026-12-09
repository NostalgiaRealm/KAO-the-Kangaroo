/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00447f7c FUN_00447f7c
 * Signature and identifiers may be inferred. Body: 00447f7c-00447faa
 * Decompiler message: 
 */

undefined4
FUN_00447f7c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
            undefined4 param_5,undefined4 param_6,int *param_7)

{
  int iVar1;
  
  iVar1 = FUN_00402e14((int *)&DAT_004416a4,'\x01',param_3);
  *(undefined4 *)(iVar1 + 4) = param_4;
  *(int *)(iVar1 + 8) = param_7[2];
  iVar1 = FUN_0040f704(param_7,iVar1);
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

