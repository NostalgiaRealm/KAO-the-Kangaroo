/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004199f8 FUN_004199f8
 * Signature and identifiers may be inferred. Body: 004199f8-00419a7a
 * Decompiler message: 
 */

void FUN_004199f8(int *param_1,undefined *param_2,undefined4 *param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 *local_10;
  undefined4 *local_c;
  undefined *local_8;
  
  puStack_20 = &stack0xfffffffc;
  local_10 = (undefined4 *)0x0;
  puStack_24 = &LAB_00419a7b;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_c = param_3;
  local_8 = param_2;
  puVar1 = FUN_00404728(0x10,"\x0e\vTFileFormat\x10");
  FUN_00407f78(local_8,(int *)&local_10);
  FUN_00403b3c(puVar1 + 1,local_10);
  *puVar1 = param_4;
  FUN_00403b3c(puVar1 + 2,local_c);
  puVar1[3] = param_5;
  FUN_0040f704(param_1,(int)puVar1);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00419a82;
  puStack_24 = (undefined1 *)0x419a7a;
  FUN_00403ae8((int *)&local_10);
  return;
}

