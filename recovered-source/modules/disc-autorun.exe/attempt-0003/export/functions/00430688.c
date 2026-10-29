/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00430688 reviewed_launcher_00430688
 * Signature and identifiers may be inferred. Body: 00430688-004306d3
 * Decompiler message: 
 */

void reviewed_launcher_00430688(int *param_1,int param_2)

{
  HBRUSH hbr;
  RECT RStack_18;
  
  if (((char)param_1[0x7a] == '\0') || (*(int *)(param_2 + 4) == *(int *)(param_2 + 8))) {
    hbr = (HBRUSH)FUN_004176ac(param_1[0x4c]);
    (**(code **)(*param_1 + 0x40))(param_1,&RStack_18);
    FillRect(*(HDC *)(param_2 + 4),&RStack_18,hbr);
  }
  *(undefined4 *)(param_2 + 0xc) = 1;
  return;
}

