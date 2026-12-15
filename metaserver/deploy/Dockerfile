# 边境社区版 · 中心逻辑服（纯逻辑形态，不含 DS）
# 需要在构建时准备 game/definitions 与 web/（仓库已含）
FROM node:24-bookworm-slim
WORKDIR /app
ENV NODE_ENV=production
COPY package.json package-lock.json ./
RUN npm ci --omit=dev
COPY index.js boundary-progress.js ./
COPY game ./game
COPY web ./web
EXPOSE 8000 6969 9000
# 运行时注入：BOUNDARY_PUBLIC_HOST（必配）、PR_MATCHSERVER_DB 等
CMD ["node", "index.js"]
