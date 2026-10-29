/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043229c FUN_0043229c
 * Signature and identifiers may be inferred. Body: 0043229c-004322d3
 * Decompiler message: 
 */

void FUN_0043229c(int param_1)

{
  tagRECT local_14;
  
  FUN_0042bcc4(param_1,&local_14.left);
  InflateRect(&local_14,1,1);
  InvalidateRect(*(HWND *)(*(int *)(param_1 + 0x24) + 0x14c),&local_14,-1);
  return;
}

