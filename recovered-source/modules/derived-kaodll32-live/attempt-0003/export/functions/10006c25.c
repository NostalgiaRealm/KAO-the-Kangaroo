/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10006c25 FUN_10006c25
 * Signature and identifiers may be inferred. Body: 10006c25-10006cac
 * Decompiler message: 
 */

bool FUN_10006c25(void)

{
  uint *puVar1;
  bool bVar2;
  uint local_6c [25];
  HFILE local_8;
  
  GetSystemDirectoryA((LPSTR)local_6c,99);
  FUN_1000b088(local_6c,(uint *)&DAT_10016168);
  puVar1 = (uint *)FUN_100026ee((ushort *)PTR_DAT_100158d4);
  FUN_1000b088(local_6c,puVar1);
  FUN_100027c6((uint *)PTR_DAT_100158d4);
  local_8 = _lopen((LPCSTR)local_6c,0);
  bVar2 = local_8 != -1;
  if (bVar2) {
    _lclose(local_8);
  }
  return !bVar2;
}

