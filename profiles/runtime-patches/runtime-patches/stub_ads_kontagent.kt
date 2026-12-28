package compat

object SdkStubs {
    private val blockedPrefixes = listOf(
        "com.amazon.device.ads.",
        "com.kontagent."
    )

    fun shouldStub(className: String): Boolean =
        blockedPrefixes.any { className.startsWith(it) }
}ص
