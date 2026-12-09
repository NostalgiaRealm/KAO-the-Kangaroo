/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044ae34 FUN_0044ae34
 * Signature and identifiers may be inferred. Body: 0044ae34-0044ae65
 * Decompiler message: 
 */

void FUN_0044ae34(int param_1)

{
  tagPOINT tStack_c;
  
  FUN_0044ad08(param_1);
  if (*(char *)(param_1 + 0x79) == '\0') {
    GetCursorPos(&tStack_c);
    FUN_0044b084(param_1,&tStack_c.x);
  }
  else if (*(char *)(param_1 + 0x79) == '\x01') {
    FUN_0044ae68(param_1);
  }
  return;
}

