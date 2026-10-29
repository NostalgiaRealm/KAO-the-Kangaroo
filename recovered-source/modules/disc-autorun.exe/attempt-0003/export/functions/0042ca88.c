/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042ca88 reviewed_launcher_0042ca88
 * Signature and identifiers may be inferred. Body: 0042ca88-0042cb57
 * Decompiler message: 
 */

void reviewed_launcher_0042ca88(undefined4 param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  HWND hWnd;
  LPRECT lpRect;
  double dVar4;
  double dVar5;
  
  if ((param_2[1] == 0) || (*(char *)(param_2[1] + 0x17c) == '\0')) {
    iVar1 = FUN_0042c260(param_2[0xe]);
    iVar2 = FUN_0042c24c(param_2[0xe]);
    dVar4 = (double)param_2[3] - (double)iVar1 * *(double *)(param_2 + 8);
    dVar5 = (double)param_2[4] - (double)iVar2 * *(double *)(param_2 + 10);
    iVar3 = FUN_00402954();
    param_2[0x11] = iVar3;
    iVar3 = FUN_00402954();
    param_2[0x12] = iVar3;
    param_2[0x13] = iVar1 + param_2[0x11];
    param_2[0x14] = iVar2 + param_2[0x12];
    (**(code **)(*param_2 + 0x28))(param_2,param_2 + 0x11,*param_2,dVar4,dVar5);
  }
  else {
    lpRect = (LPRECT)(param_2 + 0x11);
    hWnd = (HWND)FUN_00432394((int *)param_2[1]);
    GetWindowRect(hWnd,lpRect);
    iVar1 = param_2[1];
    if ((*(char *)(iVar1 + 0x17c) != '\0') && (*(int *)(iVar1 + 0x148) != 0)) {
      (**(code **)(**(int **)(iVar1 + 0x148) + 0x24))
                (*(int **)(iVar1 + 0x148),param_2[0xe],param_2[0x16],param_2 + 0x11,
                 (char)param_2[0x15]);
    }
  }
  return;
}

