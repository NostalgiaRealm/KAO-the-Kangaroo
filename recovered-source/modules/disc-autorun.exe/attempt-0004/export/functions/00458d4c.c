/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458d4c reviewed_launcher_00458d4c
 * Signature and identifiers may be inferred. Body: 00458d4c-00458dda
 * Decompiler message: 
 */

HCURSOR reviewed_launcher_00458d4c(int *param_1,int param_2)

{
  HCURSOR pHVar1;
  uint uVar2;
  int iVar3;
  undefined2 extraout_var;
  tagPOINT tStack_14;
  undefined4 uStack_c;
  
  pHVar1 = (HCURSOR)FUN_0043082c(param_1,param_2);
  if (*(int *)(param_2 + 0xc) == 0) {
    *(undefined4 *)(param_2 + 0xc) = 1;
    GetCursorPos(&tStack_14);
    uVar2 = FUN_00406e08((undefined2 *)&tStack_14);
    uStack_c._2_2_ = (undefined2)(uVar2 >> 0x10);
    iVar3 = CONCAT22(extraout_var,uStack_c._2_2_);
    uStack_c = uVar2;
    uVar2 = FUN_00406d84(uVar2,iVar3);
    iVar3 = FUN_0042d260((int)param_1,0x84,0,uVar2);
    if (iVar3 == 1) {
      pHVar1 = (HCURSOR)FUN_00448620(*(int *)PTR_DAT_0047cdc4,-4);
      pHVar1 = SetCursor(pHVar1);
    }
    else {
      pHVar1 = (HCURSOR)(iVar3 + -8);
      if (iVar3 - 6U < 2) {
        pHVar1 = (HCURSOR)FUN_00448620(*(int *)PTR_DAT_0047cdc4,-2);
        pHVar1 = SetCursor(pHVar1);
      }
    }
  }
  return pHVar1;
}

