/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433b6c reviewed_launcher_00433b6c
 * Signature and identifiers may be inferred. Body: 00433b6c-00433b96
 * Decompiler message: 
 */

void reviewed_launcher_00433b6c(int param_1,POINT *param_2)

{
  bool bVar1;
  
  FUN_00438b70(param_1,&param_2->x);
  bVar1 = FUN_00437d5c(param_1);
  if ((bVar1) && (*(char *)(param_1 + 0x62) != '\0')) {
    ImageList_GetDragImage((POINT *)0x0,param_2);
  }
  return;
}

