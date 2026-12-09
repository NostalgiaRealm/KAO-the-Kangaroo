/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10006cad FUN_10006cad
 * Signature and identifiers may be inferred. Body: 10006cad-10006ceb;10006e12-10006e16
 * Decompiler message: 
 */

ushort * FUN_10006cad(void)

{
  bool bVar1;
  undefined3 extraout_var;
  ushort *puVar2;
  
  bVar1 = FUN_10006c25();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    return (ushort *)CONCAT22((short)((uint3)extraout_var >> 8),1);
  }
  puVar2 = FUN_100026ee((ushort *)PTR_DAT_100158d4);
  return puVar2;
}

