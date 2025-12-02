// 主JavaScript文件 - FastBee物联网平台

class FastBeeApp {
    constructor() {
        this.currentPage = 'dashboard';
        this.user = null;
        this.init();
    }

    // 初始化应用
    init() {
        this.checkAuthentication();
        this.setupEventListeners();
        this.loadUserInfo();
        this.setupRouter();
    }

    // 检查认证状态
    checkAuthentication() {
        if (!isAuthenticated()) {
            window.location.href = 'login.html';
            return;
        }
    }

    // 设置事件监听器
    setupEventListeners() {
        // 菜单切换
        document.getElementById('menu-toggle').addEventListener('click', () => {
            this.toggleSidebar();
        });

        // 点击遮罩层关闭侧边栏
        document.getElementById('overlay').addEventListener('click', () => {
            this.closeSidebar();
        });

        // 退出登录
        document.getElementById('logout-btn').addEventListener('click', () => {
            this.logout();
        });

        // 导航链接点击
        document.querySelectorAll('.nav-link').forEach(link => {
            link.addEventListener('click', (e) => {
                e.preventDefault();
                const page = link.getAttribute('data-page');
                this.navigateTo(page);
                this.closeSidebar(); // 移动端点击后关闭侧边栏
            });
        });

        // 键盘快捷键
        document.addEventListener('keydown', (e) => {
            // ESC键关闭侧边栏
            if (e.key === 'Escape') {
                this.closeSidebar();
            }
            
            // Ctrl+K 打开搜索（未来功能）
            if (e.ctrlKey && e.key === 'k') {
                e.preventDefault();
                // 打开搜索功能
            }
        });

        // 窗口大小变化
        window.addEventListener('resize', () => {
            this.handleResize();
        });
    }

    // 切换侧边栏
    toggleSidebar() {
        const sidebar = document.getElementById('sidebar');
        const overlay = document.getElementById('overlay');
        
        sidebar.classList.toggle('open');
        overlay.classList.toggle('open');
    }

    // 关闭侧边栏
    closeSidebar() {
        const sidebar = document.getElementById('sidebar');
        const overlay = document.getElementById('overlay');
        
        sidebar.classList.remove('open');
        overlay.classList.remove('open');
    }

    // 处理窗口大小变化
    handleResize() {
        if (window.innerWidth >= 1024) {
            this.closeSidebar();
        }
    }

    // 导航到指定页面
    navigateTo(page) {
        if (this.currentPage === page) return;

        // 更新导航状态
        this.updateNavState(page);
        
        // 更新URL哈希
        window.location.hash = page;
        
        // 加载页面内容
        this.loadPageContent(page);
        
        this.currentPage = page;
    }

    // 更新导航状态
    updateNavState(page) {
        // 移除所有活动状态
        document.querySelectorAll('.nav-link').forEach(link => {
            link.classList.remove('active');
        });

        // 添加当前活动状态
        const activeLink = document.querySelector(`[data-page="${page}"]`);
        if (activeLink) {
            activeLink.classList.add('active');
        }

        // 更新面包屑
        this.updateBreadcrumb(page);
    }

    // 更新面包屑
    updateBreadcrumb(page) {
        const breadcrumb = document.getElementById('breadcrumb');
        const pageTitles = {
            'dashboard': '仪表盘',
            'monitor': '设备监测',
            'system': '系统配置',
            'network': '网络配置',
            'users': '用户管理',
            'protocols': '协议管理',
            'ota': 'OTA升级'
        };

        breadcrumb.innerHTML = `
            <div class="breadcrumb-item">
                <a href="#dashboard">首页</a>
            </div>
            <div class="breadcrumb-item active">${pageTitles[page] || page}</div>
        `;
    }

    // 加载页面内容
    async loadPageContent(page) {
        const contentArea = document.getElementById('page-content');
        
        // 显示加载状态
        contentArea.innerHTML = `
            <div class="loading-container">
                <div class="loading loading-lg"></div>
                <p>正在加载...</p>
            </div>
        `;

        try {
            // 动态加载页面内容
            const response = await fetch(`${page}.html`);
            if (!response.ok) throw new Error('页面加载失败');
            
            const html = await response.text();
            const parser = new DOMParser();
            const doc = parser.parseFromString(html, 'text/html');
            const pageContent = doc.querySelector('.page-content') || doc.body;
            
            // 更新页面内容
            contentArea.innerHTML = pageContent.innerHTML;
            contentArea.classList.add('fade-in');
            
            // 初始化页面特定的JavaScript
            this.initPageScripts(page);
            
        } catch (error) {
            console.error('加载页面失败:', error);
            contentArea.innerHTML = `
                <div class="error-state">
                    <h3>页面加载失败</h3>
                    <p>无法加载请求的页面，请检查网络连接或刷新页面重试。</p>
                    <button class="btn btn-primary" onclick="location.reload()">刷新页面</button>
                </div>
            `;
        }
    }

    // 初始化页面特定的脚本
    initPageScripts(page) {
        // 这里可以根据页面名称初始化特定的功能
        switch (page) {
            case 'dashboard':
                this.initDashboard();
                break;
            case 'system':
                this.initSystemConfig();
                break;
            case 'network':
                this.initNetworkConfig();
                break;
            case 'users':
                this.initUserManagement();
                break;
            // 其他页面的初始化...
        }
    }

    // 设置路由
    setupRouter() {
        // 监听哈希变化
        window.addEventListener('hashchange', () => {
            const page = window.location.hash.substring(1) || 'dashboard';
            this.navigateTo(page);
        });

        // 初始路由
        const initialPage = window.location.hash.substring(1) || 'dashboard';
        this.navigateTo(initialPage);
    }

    // 加载用户信息
    async loadUserInfo() {
        try {
            const userInfo = await getUserInfo();
            this.user = userInfo;
            this.updateUserDisplay(userInfo);
        } catch (error) {
            console.error('加载用户信息失败:', error);
        }
    }

    // 更新用户信息显示
    updateUserDisplay(userInfo) {
        const avatar = document.getElementById('user-avatar');
        const userName = document.getElementById('user-name');
        const userRole = document.getElementById('user-role');

        if (avatar) {
            avatar.textContent = userInfo.name ? userInfo.name.charAt(0).toUpperCase() : 'U';
        }
        if (userName) {
            userName.textContent = userInfo.name || '用户';
        }
        if (userRole) {
            userRole.textContent = userInfo.role || '普通用户';
        }
    }

    // 退出登录
    logout() {
        if (confirm('确定要退出登录吗？')) {
            performLogout();
            window.location.href = 'login.html';
        }
    }

    // 仪表盘初始化
    initDashboard() {
        // 初始化仪表盘图表和数据
        console.log('初始化仪表盘');
        // 这里可以添加图表初始化、数据加载等
    }

    // 系统配置初始化
    initSystemConfig() {
        // 初始化系统配置页面
        console.log('初始化系统配置');
    }

    // 网络配置初始化
    initNetworkConfig() {
        // 初始化网络配置页面
        console.log('初始化网络配置');
    }

    // 用户管理初始化
    initUserManagement() {
        // 初始化用户管理页面
        console.log('初始化用户管理');
    }
}

// 页面加载完成后初始化应用
document.addEventListener('DOMContentLoaded', function() {
    window.fastBeeApp = new FastBeeApp();
});

// 全局函数 - 显示通知
function showNotification(message, type = 'info', duration = 5000) {
    // 创建通知元素
    const notification = document.createElement('div');
    notification.className = `notification notification-${type}`;
    notification.innerHTML = `
        <div class="notification-content">
            <span class="notification-icon"></span>
            <span class="notification-message">${message}</span>
            <button class="notification-close">&times;</button>
        </div>
    `;

    // 添加到页面
    const container = document.getElementById('notification-container') || createNotificationContainer();
    container.appendChild(notification);

    // 添加关闭事件
    notification.querySelector('.notification-close').addEventListener('click', () => {
        notification.remove();
    });

    // 自动移除
    if (duration > 0) {
        setTimeout(() => {
            if (notification.parentNode) {
                notification.remove();
            }
        }, duration);
    }

    return notification;
}

// 创建通知容器
function createNotificationContainer() {
    const container = document.createElement('div');
    container.id = 'notification-container';
    container.style.cssText = `
        position: fixed;
        top: 20px;
        right: 20px;
        z-index: 9999;
        max-width: 400px;
    `;
    document.body.appendChild(container);
    return container;
}

// 全局函数 - 显示确认对话框
function showConfirm(options) {
    return new Promise((resolve) => {
        const dialog = document.createElement('div');
        dialog.className = 'confirm-dialog';
        dialog.innerHTML = `
            <div class="confirm-content">
                <h3>${options.title || '确认操作'}</h3>
                <p>${options.message || '您确定要执行此操作吗？'}</p>
                <div class="confirm-actions">
                    <button class="btn btn-secondary" id="confirm-cancel">取消</button>
                    <button class="btn ${options.danger ? 'btn-danger' : 'btn-primary'}" id="confirm-ok">
                        ${options.okText || '确定'}
                    </button>
                </div>
            </div>
        `;

        // 添加到页面
        document.body.appendChild(dialog);

        // 事件处理
        document.getElementById('confirm-cancel').addEventListener('click', () => {
            dialog.remove();
            resolve(false);
        });

        document.getElementById('confirm-ok').addEventListener('click', () => {
            dialog.remove();
            resolve(true);
        });

        // ESC键关闭
        const handleEscape = (e) => {
            if (e.key === 'Escape') {
                document.removeEventListener('keydown', handleEscape);
                dialog.remove();
                resolve(false);
            }
        };
        document.addEventListener('keydown', handleEscape);
    });
}