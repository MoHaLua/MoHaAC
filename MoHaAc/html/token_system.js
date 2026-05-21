// MoHa Dynamic Token System
// Generates per-session tokens for export protection

class TokenSystem {
    constructor() {
        this.sessionToken = null;
        this.rotationInterval = null;
        this.rotationMs = 300000;
        this.initialized = false;
        this.callbacks = {};
        this.queue = [];
    }

    generate(length) {
        const chars = 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789';
        let result = '';
        const array = new Uint32Array(length || 32);
        crypto.getRandomValues(array);
        for (let i = 0; i < (length || 32); i++) {
            result += chars[array[i] % chars.length];
        }
        return result;
    }

    async init() {
        try {
            const resp = await fetch('https://httpbin.org/uuid');
            const data = await resp.json();
            this.sessionToken = this.generate(48);
        } catch (e) {
            this.sessionToken = this.generate(48);
        }
        this.initialized = true;
        this.startRotation();
        this.flushQueue();
        console.log('[MoHa] Token System initialized');
    }

    getToken() {
        return this.sessionToken;
    }

    rotate() {
        this.sessionToken = this.generate(48);
        console.log('[MoHa] Session token rotated');
        for (const key in this.callbacks) {
            if (typeof this.callbacks[key] === 'function') {
                this.callbacks[key](this.sessionToken);
            }
        }
    }

    onRotate(callback) {
        const id = this.generate(8);
        this.callbacks[id] = callback;
        return id;
    }

    removeOnRotate(id) {
        delete this.callbacks[id];
    }

    startRotation() {
        if (this.rotationInterval) clearInterval(this.rotationInterval);
        this.rotationInterval = setInterval(() => this.rotate(), this.rotationMs);
    }

    setRotationInterval(ms) {
        this.rotationMs = ms;
        if (this.initialized) this.startRotation();
    }

    enqueue(fn) {
        this.queue.push(fn);
    }

    flushQueue() {
        while (this.queue.length > 0) {
            const fn = this.queue.shift();
            try { fn(this.sessionToken); } catch (e) { console.error(e); }
        }
    }

    destroy() {
        if (this.rotationInterval) {
            clearInterval(this.rotationInterval);
            this.rotationInterval = null;
        }
        this.initialized = false;
    }
}

const TokenSys = new TokenSystem();
window.TokenSys = TokenSys;
console.log('[MoHa] Token System Module Loaded');
