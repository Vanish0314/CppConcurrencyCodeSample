add_rules("mode.debug", "mode.release")

-- 设置全局编译标准
set_languages("c++20")

-- GoogleTest 依赖声明
add_requires("gtest")

-- 定义静态库 Lib
target("Lib")
    set_kind("static")
    add_files("Lib/*.cpp")
    add_includedirs("Lib", {public = true})

-- 自动为 Sample 目录下的每个 .cpp 文件创建可执行程序
for _, filepath in ipairs(os.files("Sample/*.cpp")) do
    local name = path.basename(filepath)
    target("Sample_" .. name)
        set_kind("binary")
        add_files(filepath)
        add_deps("Lib")
        set_group("Samples")
end

-- 测试目标
target("Test")
    set_kind("binary")
    add_files("Test/*.cpp")
    add_deps("Lib")
    add_packages("gtest")
