/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042c900 FUN_0042c900
 * Signature and identifiers may be inferred. Body: 0042c900-0042c9c1
 * Decompiler message: 
 */

void FUN_0042c900(int *param_1,char param_2,int param_3)

{
  undefined4 uVar1;
  int *piVar2;
  tagPOINT tStack_1c;
  LONG LStack_14;
  LONG LStack_10;
  
  uVar1 = FUN_00402fbc(param_1,(int)&PTR_reviewed_launcher_00432eb8_00440564);
  if (((char)uVar1 != '\0') && (*(char *)((int)param_1 + 0x8b) != '\x01')) {
    piVar2 = FUN_0040b130((int *)&DAT_0040e188,'\x01',(undefined4 *)PTR_PTR_0047ccb4);
    FUN_0040359c(piVar2);
  }
  FUN_0042d294(param_1);
  if ((DAT_0047d758 == 0) || (DAT_0047d758 == -1)) {
    DAT_0047d758 = 0;
    if ((*(byte *)(param_1 + 0x11) & 1) != 0) {
      GetCursorPos(&tStack_1c);
      FUN_0042be60(param_1,&tStack_1c.x,&LStack_14);
      tStack_1c.x = LStack_14;
      tStack_1c.y = LStack_10;
      uVar1 = FUN_00406e08((undefined2 *)&tStack_1c);
      FUN_0042d260((int)param_1,0x202,0,uVar1);
    }
    if (param_3 < 0) {
      param_3 = *(int *)(DAT_0047d748 + 8);
    }
    if (DAT_0047d758 != -1) {
      FUN_0042a83c(param_1,param_2,param_3);
    }
  }
  return;
}

