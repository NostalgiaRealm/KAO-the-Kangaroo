/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00412b00 FUN_00412b00
 * Signature and identifiers may be inferred. Body: 00412b00-00412b5a;00412b62-00412b6f
 * Decompiler message: 
 */

void FUN_00412b00(int *param_1,int *param_2,uint param_3)

{
  int iVar1;
  uint extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (param_1[0xc] == 0) {
    puStack_10 = (undefined1 *)0x412b1f;
    iVar1 = FUN_00402e14((int *)&PTR_reviewed_launcher_0040f888_0040e1e8,'\x01',param_3);
    param_1[0xc] = iVar1;
    puStack_14 = &LAB_00412b5b;
    uStack_18 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_18;
    puStack_10 = &stack0xfffffffc;
    FUN_00412b70(param_1,param_2,extraout_ECX);
    FUN_004122d4(param_1);
    *in_FS_OFFSET = uStack_18;
    puStack_10 = (undefined1 *)0x412b6c;
    puStack_14 = (undefined1 *)0x412b5a;
    FUN_00412418((int)param_1);
    return;
  }
  puStack_10 = (undefined1 *)0x412b6c;
  FUN_00412b70(param_1,param_2,param_3);
  return;
}

