/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001b10 FUN_10001b10
 * Signature and identifiers may be inferred. Body: 10001b10-10001b50
 * Decompiler message: 
 */

undefined4 FUN_10001b10(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 unaff_EDI;
  undefined4 local_7c [4];
  undefined4 uStack_6c;
  
  puVar1 = local_7c;
  for (iVar2 = 0x1b; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar1 = 0;
    puVar1 = puVar1 + 1;
  }
  local_7c[0] = 0x6c;
  (**(code **)(*DAT_100bed40 + 100))(DAT_100bed40,0,local_7c,1,0);
  DAT_10025cc4 = unaff_EDI;
  return uStack_6c;
}

