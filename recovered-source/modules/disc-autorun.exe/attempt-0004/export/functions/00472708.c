/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00472708 reviewed_launcher_00472708
 * Signature and identifiers may be inferred. Body: 00472708-004727c3
 * Decompiler message: 
 */

void reviewed_launcher_00472708(int param_1)

{
  undefined4 uVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined *puStack_20;
  undefined1 *puStack_1c;
  undefined *puStack_14;
  undefined4 *puStack_10;
  undefined *puStack_c;
  undefined *puStack_8;
  
  puStack_1c = &stack0xfffffffc;
  puStack_8 = (undefined *)0x0;
  puStack_c = (undefined *)0x0;
  puStack_10 = (undefined4 *)0x0;
  puStack_14 = (undefined *)0x0;
  puStack_20 = &UNK_004727c4;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  *(undefined1 *)(param_1 + 0x2d4) = 0;
  FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_c);
  FUN_00408584(puStack_c,(int *)&puStack_8);
  FUN_00403d70((int *)&puStack_8,(undefined4 *)"data\\lang.ini");
  uVar1 = FUN_004084b4(puStack_8);
  if ((char)uVar1 == '\0') {
    FUN_0044e604((uint *)"error: not found (data\\lang.ini)");
    FUN_0044a460();
  }
  else {
    FUN_0044a874(*(undefined4 *)PTR_DAT_0047cc8c,(int *)&puStack_14);
    FUN_00408584(puStack_14,(int *)&puStack_10);
    FUN_00403d70((int *)&puStack_10,(undefined4 *)"data\\lang.ini");
    FUN_0046e5a0(*(int **)(param_1 + 0x2d0),puStack_10);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &UNK_004727cb;
  puStack_20 = (undefined *)0x4727c3;
  FUN_00403b0c((int *)&puStack_14,4);
  return;
}

