/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a680 reviewed_launcher_0045a680
 * Signature and identifiers may be inferred. Body: 0045a680-0045a6d5
 * Decompiler message: 
 */

void reviewed_launcher_0045a680(int *param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  
  if (param_2 != param_1[0xc]) {
    if (((int *)param_1[9] == (int *)0x0) ||
       (iVar2 = (**(code **)(*(int *)param_1[9] + 0x24))(), param_2 == iVar2)) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (bVar1) {
      func_0x00459dac(param_1);
    }
    if ((HGDIOBJ)param_1[0xc] != (HGDIOBJ)0x0) {
      DeleteObject((HGDIOBJ)param_1[0xc]);
    }
    param_1[0xc] = param_2;
    if (bVar1) {
      *(undefined1 *)((int)param_1 + 0x1a) = 1;
      (**(code **)(*param_1 + 0x10))(param_1,param_1);
    }
    return;
  }
  return;
}

