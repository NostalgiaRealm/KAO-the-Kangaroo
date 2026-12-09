/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043896c reviewed_launcher_0043896c
 * Signature and identifiers may be inferred. Body: 0043896c-00438a28
 * Decompiler message: 
 */

void reviewed_launcher_0043896c(int *param_1,int *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  HIMAGELIST p_Var3;
  COLORREF CVar4;
  uint uVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int cx;
  int cy;
  
  if (param_2 == (int *)0x0) {
    FUN_00437f94(param_1);
    return;
  }
  uVar2 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_00438a2c_00437ad4);
  if ((char)uVar2 == '\0') {
    FUN_0040fe70(param_1,param_2);
  }
  else {
    FUN_00438524(param_1);
    *(undefined1 *)((int)param_1 + 0x35) = *(undefined1 *)((int)param_2 + 0x35);
    *(undefined1 *)((int)param_1 + 0x37) = *(undefined1 *)((int)param_2 + 0x37);
    FUN_00438b54(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),(char)param_2[0xd]),extraout_ECX);
    *(undefined1 *)((int)param_1 + 0x36) = *(undefined1 *)((int)param_2 + 0x36);
    p_Var3 = (HIMAGELIST)FUN_00437f30(param_2);
    FUN_00437e34((int)param_1,p_Var3);
    bVar1 = FUN_00437d5c((int)param_1);
    if (bVar1) {
      cy = param_1[9];
      cx = param_1[10];
      p_Var3 = (HIMAGELIST)FUN_00437f30(param_1);
      ImageList_SetIconSize(p_Var3,cx,cy);
    }
    else {
      FUN_00437d64(param_1);
    }
    p_Var3 = (HIMAGELIST)FUN_00437f30(param_2);
    CVar4 = ImageList_GetBkColor(p_Var3);
    uVar5 = FUN_00437b78(CVar4);
    FUN_00438530(param_1,uVar5);
    param_1[0xf] = param_2[0xf];
    FUN_0043894c(param_1,param_2);
  }
  return;
}

