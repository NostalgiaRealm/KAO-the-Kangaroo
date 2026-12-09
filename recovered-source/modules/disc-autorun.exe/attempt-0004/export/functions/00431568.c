/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00431568 reviewed_launcher_00431568
 * Signature and identifiers may be inferred. Body: 00431568-0043160e
 * Decompiler message: 
 */

void reviewed_launcher_00431568(int *param_1,int param_2)

{
  char cVar1;
  BOOL BVar2;
  HWND pHVar3;
  int *piVar4;
  int iVar5;
  
  if ((((((*(uint *)(param_2 + 4) & 0xfff0) == 0xf100) && (*(short *)(param_2 + 8) != 0x20)) &&
       (*(short *)(param_2 + 8) != 0x2d)) &&
      ((BVar2 = IsIconic((HWND)param_1[0x53]), BVar2 == 0 &&
       (pHVar3 = GetCapture(), pHVar3 == (HWND)0x0)))) &&
     ((param_1 != *(int **)(*(int *)PTR_DAT_0047cc8c + 0x38) &&
      ((piVar4 = FUN_00441ec4(param_1), piVar4 != (int *)0x0 &&
       (iVar5 = FUN_0042d260((int)piVar4,0xb017,0,param_2), iVar5 != 0)))))) {
    return;
  }
  if (((*(uint *)(param_2 + 4) & 0xfff0) == 0xf100) &&
     (cVar1 = func_0x004314b8(param_1), cVar1 != '\0')) {
    return;
  }
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  return;
}

