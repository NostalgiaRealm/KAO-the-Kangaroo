/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a720 reviewed_launcher_0045a720
 * Signature and identifiers may be inferred. Body: 0045a720-0045a76c
 * Decompiler message: 
 */

void reviewed_launcher_0045a720(int param_1,int *param_2)

{
  int *piVar1;
  int iStack_10;
  
  iStack_10 = 0;
  piVar1 = *(int **)(*(int *)(param_1 + 0x20) + 8);
  if (piVar1 != (int *)0x0) {
    iStack_10 = FUN_0041139c(piVar1);
  }
  (**(code **)(*param_2 + 8))(param_2,&iStack_10,4);
  if (0 < iStack_10) {
    (**(code **)(*param_2 + 8))
              (param_2,*(undefined4 *)(*(int *)(*(int *)(param_1 + 0x20) + 8) + 4),iStack_10);
  }
  return;
}

