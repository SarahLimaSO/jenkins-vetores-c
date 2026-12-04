
pipeline {
    agent any

    options {
        skipDefaultCheckout(true)
    }

    stages {
        stage('Checkout') {
            agent {
                docker {
                    image 'jenkins-vetores-ci:1.0'
                    reuseNode true
                }
            }
            steps {
                checkout scm
            }
        }

        stage('Análise estática') {
            agent {
                docker {
                    image 'jenkins-vetores-ci:1.0'
                    reuseNode true
                }
            }
            steps {
                sh 'cppcheck --enable=all --inconclusive --std=c11 -I include src/ include/'
            }
        }

        stage('Build') {
            agent {
                docker {
                    image 'jenkins-vetores-ci:1.0'
                    reuseNode true
                }
            }
            steps {
                sh 'cmake -S . -B build -DENABLE_COVERAGE=ON'
                sh 'cmake --build build'
            }
        }

        stage('Test') {
            agent {
                docker {
                    image 'jenkins-vetores-ci:1.0'
                    reuseNode true
                }
            }
            steps {
                sh 'find build -type f -name "*.gcda" -delete'

                catchError(buildResult: 'UNSTABLE', stageResult: 'FAILURE') {
                    sh 'ctest --test-dir build --output-on-failure'
                }
            }
        }

        stage('Code Coverage') {
            agent {
                docker {
                    image 'jenkins-vetores-ci:1.0'
                    reuseNode true
                }
            }
            when {
                expression {
                    currentBuild.currentResult == 'SUCCESS'
                }
            }
            steps {
                sh 'mkdir -p coverage'

                sh '''
                    gcovr --root . \
                        --filter 'src/' \
                        --print-summary \
                        --html-details coverage/index.html \
                        build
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