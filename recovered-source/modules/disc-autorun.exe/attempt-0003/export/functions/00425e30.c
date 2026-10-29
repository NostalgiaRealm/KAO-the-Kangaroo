/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425e30 reviewed_launcher_00425e30
 * Signature and identifiers may be inferred. Body: 00425e30-00425e81
 * Decompiler message: 
 */

void reviewed_launcher_00425e30(int *param_1,int param_2)

{
  HBRUSH hbr;
  RECT RStack_18;
  
  if (*(char *)((int)param_1 + 0x1fa) == '\x01') {
    hbr = (HBRUSH)FUN_004176ac(*(int *)(param_1[9] + 0x130));
    (**(code **)(*param_1 + 0x40))(param_1,&RStack_18);
    FillRect(*(HDC *)(param_2 + 4),&RStack_18,hbr);
    *(undefined4 *)(param_2 + 0xc) = 1;
  }
  else {
    (**(code **)(*param_1 + -0x10))(param_1,param_2);
  }
  return;
}

