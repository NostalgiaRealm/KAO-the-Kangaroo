/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043e680 FUN_0043e680
 * Signature and identifiers may be inferred. Body: 0043e680-0043e726
 * Decompiler message: 
 */

int FUN_0043e680(int param_1,HMENU param_2,UINT param_3,UINT param_4,int param_5,char *param_6)

{
  undefined4 uVar1;
  UINT UVar2;
  int iVar3;
  undefined4 local_8;
  
  uVar1 = FUN_0043ddec(param_1);
  if ((char)uVar1 == '\0') {
    iVar3 = GetMenuStringA(param_2,param_3,param_6,param_5,param_4);
  }
  else {
    local_8 = 0;
    UVar2 = GetMenuState(param_2,param_3,param_4);
    if ((UVar2 & 0x10) == 0) {
      UVar2 = GetMenuItemID(param_2,param_3);
      if (UVar2 != 0xffffffff) {
        local_8 = FUN_0043dcbc(param_1);
      }
    }
    else {
      GetSubMenu(param_2,param_3);
      local_8 = FUN_0043dcbc(param_1);
    }
    if (local_8 == 0) {
      iVar3 = 0;
    }
    else {
      *param_6 = '\0';
      FUN_004087ac(param_6,*(undefined **)(local_8 + 0x24),param_5);
      iVar3 = FUN_004086c4(param_6);
    }
  }
  return iVar3;
}

