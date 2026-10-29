/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00472814 reviewed_launcher_00472814
 * Signature and identifiers may be inferred. Body: 00472814-0047292c
 * Decompiler message: 
 */

void reviewed_launcher_00472814(undefined4 param_1,uint *param_2,char param_3)

{
  undefined4 *in_FS_OFFSET;
  undefined1 uVar1;
  undefined4 uStack_1c;
  undefined *puStack_18;
  undefined1 *puStack_14;
  uint *puStack_8;
  
  puStack_14 = (undefined1 *)0x472829;
  puStack_8 = param_2;
  FUN_00403f1c((int)param_2);
  puStack_18 = &UNK_0047292d;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  uVar1 = param_3 == '\0';
  if ((bool)uVar1) {
    puStack_14 = &stack0xfffffffc;
    FUN_00403e78(puStack_8,(uint *)"BUTTON_PL");
    if ((bool)uVar1) {
      func_0x00472a3c(param_1,&UNK_00472958);
    }
    FUN_00403e78(puStack_8,(uint *)"BUTTON_ENG");
    if ((bool)uVar1) {
      func_0x00472a3c(param_1,&UNK_00472978);
    }
    FUN_00403e78(puStack_8,(uint *)"BUTTON_DE");
    if ((bool)uVar1) {
      func_0x00472a3c(param_1,&UNK_00472998);
    }
    FUN_00403e78(puStack_8,(uint *)"BUTTON_ESP");
    if ((bool)uVar1) {
      func_0x00472a3c(param_1,&UNK_004729b8);
    }
    FUN_00403e78(puStack_8,(uint *)"BUTTON_ITA");
    if ((bool)uVar1) {
      func_0x00472a3c(param_1,&UNK_004729d8);
    }
    FUN_00403e78(puStack_8,(uint *)"BUTTON_NE");
    if ((bool)uVar1) {
      func_0x00472a3c(param_1,&UNK_004729f8);
    }
    FUN_00403e78(puStack_8,(uint *)"BUTTON_CZ");
    if ((bool)uVar1) {
      func_0x00472a3c(param_1,&UNK_00472a18);
    }
    FUN_00403e78(puStack_8,(uint *)"BUTTON_FR");
    if ((bool)uVar1) {
      func_0x00472a3c(param_1,&UNK_00472a38);
    }
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &UNK_00472934;
  puStack_18 = (undefined *)0x47292c;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

