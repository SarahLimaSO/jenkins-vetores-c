pipeline {
    agent any

    options {
        disableConcurrentBuilds()
    }

    stages {
        stage('Checkout') {
            steps {
                sh '''
                    set -eu

                    docker volume create jenkins-vetores-workspace

                    docker run --rm \
                        -v jenkins-vetores-workspace:/workspace \
                        alpine:latest \
                        sh -c "find /workspace -mindepth 1 -maxdepth 1 -exec rm -rf {} +"

                    bash -o pipefail -c '
                        tar \
                            --exclude="./.git" \
                            --exclude="./build" \
                            --exclude="./coverage" \
                            -czf - . |
                        docker run -i --rm \
                            -v jenkins-vetores-workspace:/workspace \
                            alpine:latest \
                            tar -xzf - -C /workspace
                    '

                    docker compose -f compose/checkout.yaml run --build --rm checkout
                '''
            }
        }

        stage('Análise estática') {
            steps {
                sh 'docker compose -f compose/analiseEstatica.yaml run --rm analise-estatica'
            }
        }

        stage('Build') {
            steps {
                sh 'docker compose -f compose/build.yaml run --rm build'
            }
        }

        stage('Test') {
            steps {
                catchError(buildResult: 'UNSTABLE', stageResult: 'FAILURE') {
                    sh 'docker compose -f compose/test.yaml run --rm test'
                }
            }
        }

        stage('Code Coverage') {
            when {
                expression {
                    currentBuild.currentResult == 'SUCCESS'
                }
            }
            steps {
                sh 'docker compose -f compose/coverage.yaml run --rm coverage'

                sh '''
                    bash -o pipefail -c '
                        docker run --rm \
                            -v jenkins-vetores-workspace:/workspace:ro \
                            alpine:latest \
                            tar -czf - -C /workspace coverage |
                        tar -xzf - -C "$WORKSPACE"
                    '
                '''

                archiveArtifacts artifacts: 'coverage/**',
                                 fingerprint: true
            }
        }
    }

    post {
        always {
            echo 'Pipeline finalizado.'
        }
        success {
            echo 'Todas as etapas foram executadas com sucesso! =)'
        }
        failure {
            echo 'O pipeline apresentou uma falha :('
        }
    }
}