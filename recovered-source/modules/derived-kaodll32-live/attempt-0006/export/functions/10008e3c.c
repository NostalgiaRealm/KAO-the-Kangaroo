/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008e3c FUN_10008e3c
 * Signature and identifiers may be inferred. Body: 10008e3c-10008ed8
 * Decompiler message: 
 */

int __cdecl FUN_10008e3c(undefined1 *param_1)

{
  char *pcVar1;
  int iVar2;
  UINT UVar3;
  int local_70;
  int local_6c;
  CHAR local_68 [100];
  
  GetLogicalDriveStringsA(100,local_68);
  local_6c = 0;
  local_70 = 0;
  *param_1 = 0;
  while (local_68[local_6c] != '\0') {
    UVar3 = GetDriveTypeA(local_68 + local_6c);
    if (UVar3 == 5) {
      param_1[local_70] = local_68[local_6c];
      local_70 = local_70 + 1;
    }
    do {
      iVar2 = local_6c + 1;
      pcVar1 = local_68 + local_6c;
      local_6c = iVar2;
    } while (*pcVar1 != '\0');
  }
  param_1[local_70] = 0;
  return local_70;
}

