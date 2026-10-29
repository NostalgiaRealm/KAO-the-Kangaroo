/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004460ec reviewed_launcher_004460ec
 * Signature and identifiers may be inferred. Body: 004460ec-0044614a
 * Decompiler message: 
 */

void reviewed_launcher_004460ec(int *param_1,int param_2)

{
  HBRUSH hbr;
  RECT RStack_18;
  
  if (*(char *)((int)param_1 + 0x217) == '\x01') {
    if ((*(char *)((int)param_1 + 0x217) == '\x01') && ((*(byte *)(param_1 + 8) & 0x10) == 0)) {
      hbr = (HBRUSH)FUN_004176ac(*(int *)(*(int *)(DAT_0047d7d0 + 0x38) + 0x130));
      (**(code **)(*param_1 + 0x40))(param_1,&RStack_18);
      FillRect(*(HDC *)(param_2 + 4),&RStack_18,hbr);
    }
    else {
      (**(code **)(*param_1 + -0x10))(param_1,param_2);
    }
  }
  return;
}

