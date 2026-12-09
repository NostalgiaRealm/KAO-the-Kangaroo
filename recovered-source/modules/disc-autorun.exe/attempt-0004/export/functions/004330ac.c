/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004330ac reviewed_launcher_004330ac
 * Signature and identifiers may be inferred. Body: 004330ac-00433138
 * Decompiler message: 
 */

void reviewed_launcher_004330ac(int *param_1,int param_2)

{
  LPRECT lprc;
  int iVar1;
  
  (**(code **)(*param_1 + -0x10))(param_1,param_2);
  lprc = *(LPRECT *)(param_2 + 8);
  InflateRect(lprc,-param_1[0x4b],-param_1[0x4b]);
  if (*(char *)((int)param_1 + 0x125) != '\0') {
    iVar1 = 0;
    if (*(char *)((int)param_1 + 0x123) != '\0') {
      iVar1 = param_1[0x4a];
    }
    if ((char)param_1[0x49] != '\0') {
      iVar1 = iVar1 + param_1[0x4a];
    }
    if ((*(byte *)((int)param_1 + 0x122) & 1) != 0) {
      lprc->left = lprc->left + iVar1;
    }
    if ((*(byte *)((int)param_1 + 0x122) & 2) != 0) {
      lprc->top = lprc->top + iVar1;
    }
    if ((*(byte *)((int)param_1 + 0x122) & 4) != 0) {
      lprc->right = lprc->right - iVar1;
    }
    if ((*(byte *)((int)param_1 + 0x122) & 8) != 0) {
      lprc->bottom = lprc->bottom - iVar1;
    }
  }
  return;
}

