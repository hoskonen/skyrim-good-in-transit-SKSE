-- include subprojects
includes("lib/commonlibsse-ng")

-- set project constants
set_project("goods-in-transit")
set_version("0.0.0")
set_license("GPL-3.0")
set_languages("c++23")
set_warnings("allextra")

-- add common rules
add_rules("mode.debug", "mode.releasedbg")
add_rules("plugin.vsxmake.autoupdate")

-- define targets
target("GoodsInTransit")
    add_rules("commonlibsse-ng.plugin", {
        name = "GoodsInTransit",
        author = "hoskope",
        description = "Native SKSE helpers for Goods In Transit"
    })

    on_install(function(target)
        local installdir = path.join(os.getenv("XSE_TES5_MODS_PATH"), "Goods In Transit [DEV]", "SKSE", "Plugins")
        os.mkdir(installdir)
        os.cp(path.join(target:targetdir(), target:name() .. ".dll"), installdir)
        os.trycp(path.join(target:targetdir(), target:name() .. ".pdb"), installdir)
    end)

    -- add src files
    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_includedirs("src")
    set_pcxxheader("src/pch.h")
