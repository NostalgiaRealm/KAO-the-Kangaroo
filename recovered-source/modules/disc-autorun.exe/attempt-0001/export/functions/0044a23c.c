/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044a23c FUN_0044a23c
 * Signature and identifiers may be inferred. Body: 0044a23c-0044a296
 * Decompiler message: 
 */

void FUN_0044a23c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 *puVar1;
  
  if (*(char *)(param_1 + 0x94) == '\0') {
    if (*(HWND *)(param_1 + 0x24) != (HWND)0x0) {
      SendMessageA(*(HWND *)(param_1 + 0x24),0xb020,0,(LPARAM)&param_4);
    }
  }
  else {
    FUN_0040f840(*(undefined4 **)(param_1 + 0x98));
    puVar1 = (undefined4 *)FUN_00402704(8);
    *puVar1 = param_4;
    puVar1[1] = param_5;
    FUN_0040f704(*(int **)(param_1 + 0x98),(int)puVar1);
  }
  return;
}

